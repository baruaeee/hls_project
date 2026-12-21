function [q_out, r_out, u_esc_out, is_escape_out, valid_out, last_out, tready_out] = ...
    axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, k_in, reset_rsvd)
%#codegen
% Golomb-Rice unpacker with direct bit-slice extraction and narrow remainder logic.

    Q_MAX = uint8(15);

    persistent bit_buf avail_bits saw_tlast
    if isempty(bit_buf) || reset_rsvd
        bit_buf    = uint64(0);
        avail_bits = uint8(0);
        saw_tlast  = false;
    end

    q_out         = uint8(0);
    r_out         = uint8(0);
    u_esc_out     = uint16(0);
    is_escape_out = false;
    valid_out     = false;
    last_out      = false;

    can_accept = (avail_bits <= uint8(32));
    tready_out = can_accept;

    buf_next   = bit_buf;
    avail_next = avail_bits;
    last_next  = saw_tlast;

    % 1. Merge incoming 32-bit word into MSB-aligned 64-bit buffer
    if tvalid_in && can_accept
        shift_left = int32(32) - int32(avail_next);
        word_u64   = uint64(tdata_in);
        buf_next   = bitor(buf_next, bitshift(word_u64, shift_left));
        avail_next = avail_next + uint8(32);
        if tlast_in
            last_next = true;
        end
    end

    % 2. Extract top-15 unary bits (63:49), stop bit (48), and escape field (47:37)
    if avail_next > uint8(0)
        if avail_next > Q_MAX
            max_scan = Q_MAX;
        else
            max_scan = avail_next;
        end

        top15    = uint16(bitand(bitshift(buf_next, -49), uint64(32767)));
        stop_bit = bitand(bitshift(buf_next, -48), uint64(1)) ~= uint64(0);
        esc_11   = uint16(bitand(bitshift(buf_next, -37), uint64(2047)));

        found_one = false;
        q_cnt     = max_scan;

        if (max_scan >= uint8(1))  && (bitand(top15, uint16(16384)) ~= uint16(0)); q_cnt = uint8(0);  found_one = true;
        elseif (max_scan >= uint8(2))  && (bitand(top15, uint16(8192))  ~= uint16(0)); q_cnt = uint8(1);  found_one = true;
        elseif (max_scan >= uint8(3))  && (bitand(top15, uint16(4096))  ~= uint16(0)); q_cnt = uint8(2);  found_one = true;
        elseif (max_scan >= uint8(4))  && (bitand(top15, uint16(2048))  ~= uint16(0)); q_cnt = uint8(3);  found_one = true;
        elseif (max_scan >= uint8(5))  && (bitand(top15, uint16(1024))  ~= uint16(0)); q_cnt = uint8(4);  found_one = true;
        elseif (max_scan >= uint8(6))  && (bitand(top15, uint16(512))   ~= uint16(0)); q_cnt = uint8(5);  found_one = true;
        elseif (max_scan >= uint8(7))  && (bitand(top15, uint16(256))   ~= uint16(0)); q_cnt = uint8(6);  found_one = true;
        elseif (max_scan >= uint8(8))  && (bitand(top15, uint16(128))   ~= uint16(0)); q_cnt = uint8(7);  found_one = true;
        elseif (max_scan >= uint8(9))  && (bitand(top15, uint16(64))    ~= uint16(0)); q_cnt = uint8(8);  found_one = true;
        elseif (max_scan >= uint8(10)) && (bitand(top15, uint16(32))    ~= uint16(0)); q_cnt = uint8(9);  found_one = true;
        elseif (max_scan >= uint8(11)) && (bitand(top15, uint16(16))    ~= uint16(0)); q_cnt = uint8(10); found_one = true;
        elseif (max_scan >= uint8(12)) && (bitand(top15, uint16(8))     ~= uint16(0)); q_cnt = uint8(11); found_one = true;
        elseif (max_scan >= uint8(13)) && (bitand(top15, uint16(4))     ~= uint16(0)); q_cnt = uint8(12); found_one = true;
        elseif (max_scan >= uint8(14)) && (bitand(top15, uint16(2))     ~= uint16(0)); q_cnt = uint8(13); found_one = true;
        elseif (max_scan >= uint8(15)) && (bitand(top15, uint16(1))     ~= uint16(0)); q_cnt = uint8(14); found_one = true;
        end

        % 3. Escape codeword (27 bits) or normal Golomb-Rice codeword (q + 1 + k bits)
        if (q_cnt == Q_MAX) && (~found_one)
            if (avail_next >= uint8(27)) && stop_bit
                q_out         = Q_MAX;
                r_out         = uint8(0);
                u_esc_out     = esc_11;
                is_escape_out = true;
                valid_out     = true;

                buf_next   = bitshift(buf_next, 27);
                avail_next = avail_next - uint8(27);
            end
        elseif found_one
            k_u8     = bitand(uint8(k_in), uint8(15));
            req_bits = q_cnt + uint8(1) + k_u8;
            if avail_next >= req_bits
                r_out         = extract_remainder_u8(buf_next, req_bits, k_u8);
                q_out         = q_cnt;
                u_esc_out     = uint16(0);
                is_escape_out = false;
                valid_out     = true;

                buf_next   = bitshift(buf_next, int32(req_bits));
                avail_next = avail_next - req_bits;
            end
        end
    end

    % 4. Flush / last_out when tlast seen and no full codeword can complete
    if last_next && (~valid_out)
        k_u8           = bitand(uint8(k_in), uint8(15));
        top_bit_is_one = bitand(bitshift(buf_next, -63), uint64(1)) ~= uint64(0);
        if (avail_next < uint8(1)) || (top_bit_is_one && (avail_next < (uint8(1) + k_u8)))
            last_out  = true;
            last_next = false;
        end
    end

    bit_buf    = buf_next;
    avail_bits = avail_next;
    saw_tlast  = last_next;
end

function rem_u8 = extract_remainder_u8(buf_u64, req_bits_u8, k_u8)
%#codegen
% Extracts k-bit remainder immediately following (q_cnt + 1) unary bits.
    rem_u8 = uint8(0);
    if k_u8 > uint8(0)
        shift_right = int32(64) - int32(req_bits_u8);
        shifted_u64 = bitshift(buf_u64, -shift_right);
        % Remainder is at most 8 bits wide; mask in 16-bit domain before narrowing
        k_mask_u16  = bitshift(uint16(1), int32(k_u8)) - uint16(1);
        rem_u8      = uint8(bitand(uint16(bitand(shifted_u64, uint64(255))), k_mask_u16));
    end
end