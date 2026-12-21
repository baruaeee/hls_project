function [q_out, r_out, u_esc_out, is_escape_out, valid_out, last_out, tready_out] = ...
    axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, k_in, reset)

    Q_MAX = uint8(15);

    % Stage 1 persistent buffer state (latched after pop & AXI refill)
    persistent s1_hi s1_lo s1_cnt s1_tlast s1_init;

    % Stage 2 persistent pre-scanned prefix state (computed from Stage 1)
    persistent p_q p_has_stop p_is_esc p_active;

    if isempty(s1_init) || reset
        s1_hi    = uint32(0);
        s1_lo    = uint32(0);
        s1_cnt   = uint8(0);
        s1_tlast = false;
        s1_init  = true;

        p_q        = uint8(0);
        p_has_stop = false;
        p_is_esc   = false;
        p_active   = false;
    end

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    data_u32 = uint32(tdata_in);
    valid_in = logical(tvalid_in);
    last_in  = logical(tlast_in);
    k_val    = bitand(uint8(k_in), uint8(15));

    % --- Stage 2 (Consumer side): Pop current codeword using pre-scanned p_* ---
    can_load   = (s1_cnt <= uint8(32));
    tready_out = can_load;

    [hi_pop, lo_pop, cnt_pop, q_out, r_out, u_esc_out, is_escape_out, valid_out] = ...
        extract_and_pop_stage(s1_hi, s1_lo, s1_cnt, p_active, p_has_stop, p_is_esc, p_q, k_val, Q_MAX);

    % --- Stage 1 (Buffer side): Refill from AXI & latch next buffer state ---
    [hi_next, lo_next, cnt_next, tlast_next, last_out] = ...
        refill_and_tlast_stage(hi_pop, lo_pop, cnt_pop, s1_tlast, ...
                               data_u32, valid_in && can_load, last_in, valid_out);

    % --- Flat LUT leading-zero scan on current/next buffer for next cycle ---
    [q_next, stop_next, esc_next, act_next] = scan_top16_flat_lut(hi_next, cnt_next, Q_MAX);

    % Update persistent registers
    s1_hi    = hi_next;
    s1_lo    = lo_next;
    s1_cnt   = cnt_next;
    s1_tlast = tlast_next;

    p_q        = q_next;
    p_has_stop = stop_next;
    p_is_esc   = esc_next;
    p_active   = act_next;
end

function [q_det, stop_det, esc_det, act_det] = scan_top16_flat_lut(hi_word, avail_cnt, Q_MAX)
% Flat constant LUT for 16-bit leading-zero count (no nested switch trees).
% Index 1..16 corresponds to 4-bit nibble values 0..15:
%   nibble = 0 (0000) -> no '1' in nibble (lz = 4)
%   nibble = 1 (0001) -> lz = 3
%   nibble = 2..3 (001x) -> lz = 2
%   nibble = 4..7 (01xx) -> lz = 1
%   nibble = 8..15 (1xxx) -> lz = 0

    nib_lz_lut    = uint8([4, 3, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0]);
    nib_has1_lut  = [false, true, true, true, true, true, true, true, ...
                     true, true, true, true, true, true, true, true];

    q_det    = uint8(0);
    stop_det = false;
    esc_det  = false;
    act_det  = false;

    if avail_cnt > uint8(0)
        w16 = uint16(bitshift(hi_word, -int8(16)));

        n3 = bitand(bitshift(w16, -int8(12)), uint16(15)) + uint16(1);
        n2 = bitand(bitshift(w16, -int8(8)),  uint16(15)) + uint16(1);
        n1 = bitand(bitshift(w16, -int8(4)),  uint16(15)) + uint16(1);
        n0 = bitand(w16,                      uint16(15)) + uint16(1);

        has3 = nib_has1_lut(n3);
        has2 = nib_has1_lut(n2);
        has1 = nib_has1_lut(n1);
        has0 = nib_has1_lut(n0);

        lz3 = nib_lz_lut(n3);
        lz2 = uint8(4)  + nib_lz_lut(n2);
        lz1 = uint8(8)  + nib_lz_lut(n1);
        lz0 = uint8(12) + nib_lz_lut(n0);

        if has3
            q_cnt   = lz3;
            found_1 = true;
        elseif has2
            q_cnt   = lz2;
            found_1 = true;
        elseif has1
            q_cnt   = lz1;
            found_1 = true;
        elseif has0
            q_cnt   = lz0;
            found_1 = true;
        else
            q_cnt   = Q_MAX;
            found_1 = false;
        end

        q_det    = q_cnt;
        stop_det = found_1 && (uint16(avail_cnt) > uint16(q_cnt));
        esc_det  = stop_det && (q_cnt >= Q_MAX);
        act_det  = true;
    end
end

function [hi_out, lo_out, cnt_out, q_o, r_o, esc_o, is_esc_o, vld_o] = ...
    extract_and_pop_stage(hi_in, lo_in, cnt_in, active, has_stop, is_esc, q_prev, k_val, Q_MAX)

    hi_out   = hi_in;
    lo_out   = lo_in;
    cnt_out  = cnt_in;
    q_o      = uint8(0);
    r_o      = uint8(0);
    esc_o    = uint16(0);
    is_esc_o = false;
    vld_o    = false;

    if active && has_stop
        if is_esc
            if cnt_in >= uint8(27)
                esc_o    = uint16(bitand(bitshift(hi_in, -int8(5)), uint32(2047)));
                q_o      = Q_MAX;
                is_esc_o = true;
                vld_o    = true;
                [hi_out, lo_out, cnt_out] = shift_left_pair32(hi_in, lo_in, cnt_in, uint8(27));
            end
        else
            req_u8 = q_prev + uint8(1) + k_val;
            if cnt_in >= req_u8
                if k_val > uint8(0)
                    rem_mask = bitshift(uint32(1), int8(k_val)) - uint32(1);
                    if req_u8 <= uint8(32)
                        r_sh = uint8(32) - req_u8;
                        r_o  = uint8(bitand(bitshift(hi_in, -int8(r_sh)), rem_mask));
                    else
                        lo_sh = uint8(64) - req_u8;
                        r_o   = uint8(bitand(bitshift(lo_in, -int8(lo_sh)), rem_mask));
                    end
                end
                q_o   = q_prev;
                vld_o = true;
                [hi_out, lo_out, cnt_out] = shift_left_pair32(hi_in, lo_in, cnt_in, req_u8);
            end
        end
    end
end

function [hi_out, lo_out, cnt_out, lst_out, last_o] = ...
    refill_and_tlast_stage(hi_in, lo_in, cnt_in, lst_in, data_u32, do_load, last_in, valid_out)

    hi_out  = hi_in;
    lo_out  = lo_in;
    cnt_out = cnt_in;
    lst_out = lst_in;
    last_o  = false;

    if do_load
        if cnt_out == uint8(0)
            hi_out = data_u32;
            lo_out = uint32(0);
        elseif cnt_out < uint8(32)
            hi_out = bitor(hi_out, bitshift(data_u32, -int8(cnt_out)));
            lo_out = bitshift(data_u32, int8(uint8(32) - cnt_out));
        else
            lo_out = data_u32;
        end
        cnt_out = cnt_out + uint8(32);
        if last_in
            lst_out = true;
        end
    end

    if lst_out && ~valid_out && (cnt_out == uint8(0))
        last_o  = true;
        lst_out = false;
    end
end

function [hi_out, lo_out, cnt_out] = shift_left_pair32(hi_in, lo_in, cnt_in, n_drop)
    if n_drop < uint8(32)
        hi_out = bitor(bitshift(hi_in, int8(n_drop)), ...
                       bitshift(lo_in, -int8(uint8(32) - n_drop)));
        lo_out = bitshift(lo_in, int8(n_drop));
    else
        hi_out = bitshift(lo_in, int8(n_drop - uint8(32)));
        lo_out = uint32(0);
    end
    cnt_out = cnt_in - n_drop;
end