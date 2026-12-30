function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_in, reset)
%#codegen
% AXI_GOLOMB_RICE_UNPACK_BITSERIAL
% Bit-serial Golomb-Rice unpacker with 11-bit escape payload support.
% Explicit integer widths avoid Fixed-Point Designer auto-narrowing bugs
% on bit_buf, avail_bits, r_shift, and shift_left.

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    persistent bit_buf avail_bits last_flag
    persistent state q_cnt r_shift bit_idx k_latch

    S_Q   = uint8(0);
    S_R   = uint8(1);
    S_ESC = uint8(2);

    if isempty(bit_buf) || logical(reset)
        bit_buf    = uint64(0);
        avail_bits = uint8(0);
        last_flag  = false;
        state      = S_Q;
        q_cnt      = uint8(0);
        r_shift    = uint16(0);
        bit_idx    = uint8(0);
        k_latch    = uint8(0);
    end

    % Next-state locals (exact explicit types)
    buf_n   = uint64(bit_buf);
    avail_n = uint8(avail_bits);
    last_n  = logical(last_flag);
    state_n = uint8(state);
    q_n     = uint8(q_cnt);
    r_n     = uint16(r_shift);
    idx_n   = uint8(bit_idx);
    k_n     = uint8(k_latch);
    u_n     = uint16(0);
    vld_n   = false;

    % 1. Consume 1 MSB from bit_buf if available
    if avail_n > uint8(0)
        cur_bit = uint16(bitand(bitshift(buf_n, -63), uint64(1)));
        buf_n   = bitshift(buf_n, 1);
        avail_n = uint8(avail_n - uint8(1));

        if state == S_Q
            if cur_bit == uint16(0)
                if q_cnt < uint8(15)
                    q_n = uint8(q_cnt + uint8(1));
                else
                    q_n = uint8(15);
                end
            else
                if q_cnt >= uint8(15)
                    state_n = S_ESC;
                    idx_n   = uint8(0);
                    r_n     = uint16(0);
                else
                    k_clamped = bitand(uint8(k_in), uint8(15));
                    if k_clamped > uint8(8)
                        k_clamped = uint8(8);
                    end
                    if k_clamped == uint8(0)
                        % Zero-remainder fast path: emit q immediately
                        u_n     = uint16(q_cnt);
                        vld_n   = true;
                        q_n     = uint8(0);
                        state_n = S_Q;
                        idx_n   = uint8(0);
                        r_n     = uint16(0);
                    else
                        k_n     = k_clamped;
                        state_n = S_R;
                        idx_n   = uint8(0);
                        r_n     = uint16(0);
                    end
                end
            end

        elseif state == S_R
            r_n = bitor(bitshift(uint16(r_shift), 1), cur_bit);
            if uint8(bit_idx + uint8(1)) >= k_latch
                u_n     = bitor(bitshift(uint16(q_cnt), int32(k_latch)), r_n);
                vld_n   = true;
                q_n     = uint8(0);
                state_n = S_Q;
                idx_n   = uint8(0);
            else
                idx_n = uint8(bit_idx + uint8(1));
            end

        elseif state == S_ESC
            r_n = bitor(bitshift(uint16(r_shift), 1), cur_bit);
            if uint8(bit_idx + uint8(1)) >= uint8(11)
                u_n     = bitand(r_n, uint16(2047));
                vld_n   = true;
                q_n     = uint8(0);
                state_n = S_Q;
                idx_n   = uint8(0);
            else
                idx_n = uint8(bit_idx + uint8(1));
            end
        end
    end

    % 2. AXI refill (always aligned to post-consume avail_n in 0..31)
    can_accept = (avail_bits <= uint8(32)) && (~last_flag);
    tready_out = can_accept;
    if logical(tvalid_in) && can_accept
        shift_left = uint8(uint8(32) - avail_n);
        word64     = bitshift(uint64(uint32(tdata_in)), int32(shift_left));
        buf_n      = bitor(buf_n, word64);
        avail_n    = uint8(avail_n + uint8(32));
        if logical(tlast_in)
            last_n = true;
        end
    end

    % 3. Commit state
    bit_buf    = buf_n;
    avail_bits = avail_n;
    last_flag  = last_n;
    state      = state_n;
    q_cnt      = q_n;
    r_shift    = r_n;
    bit_idx    = idx_n;
    k_latch    = k_n;

    u_rec     = bitand(u_n, uint16(2047));
    u_valid   = vld_n;
    saw_tlast = last_flag;
end
