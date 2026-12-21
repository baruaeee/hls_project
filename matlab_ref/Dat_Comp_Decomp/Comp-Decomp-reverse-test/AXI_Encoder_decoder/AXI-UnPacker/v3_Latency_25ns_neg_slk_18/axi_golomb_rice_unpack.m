function [q_out, r_out, u_esc_out, is_escape_out, valid_out, last_out, tready_out] = ...
    axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, k_in, reset_rsvd)
%#codegen
% Restructured Golomb-Rice unpacker with loop-free top-15-bit leading-zero scan.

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

    % 1. Merge incoming 32-bit word into MSB-aligned buffer when space allows
    if tvalid_in && can_accept
        shift_left = int32(32) - int32(avail_next);
        buf_next   = bitor(buf_next, bitshift(uint64(tdata_in), shift_left));
        avail_next = avail_next + uint8(32);
        if tlast_in
            last_next = true;
        end
    end

    % 2. Flat top-15-bit scan (bits 63 down to 49) without a loop
    if avail_next > uint8(0)
        if avail_next > Q_MAX
            max_scan = Q_MAX;
        else
            max_scan = avail_next;
        end

        % Extract top 15 bits (bits 63:49) into bits 14:0 as uint16 (0..32767)
        top15 = uint16(bitand(bitshift(buf_next, -49), uint64(32767)));

        % Find first '1' from MSB (bit 14 -> q=0) down to LSB (bit 0 -> q=14)
        found_one = false;
        q_cnt     = max_scan;

        if (max_scan >= uint8(1)) && (bitand(top15, uint16(16384)) ~= uint16(0))
            q_cnt = uint8(0); found_one = true;
        elseif (max_scan >= uint8(2)) && (bitand(top15, uint16(8192)) ~= uint16(0))
            q_cnt = uint8(1); found_one = true;
        elseif (max_scan >= uint8(3)) && (bitand(top15, uint16(4096)) ~= uint16(0))
            q_cnt = uint8(2); found_one = true;
        elseif (max_scan >= uint8(4)) && (bitand(top15, uint16(2048)) ~= uint16(0))
            q_cnt = uint8(3); found_one = true;
        elseif (max_scan >= uint8(5)) && (bitand(top15, uint16(1024)) ~= uint16(0))
            q_cnt = uint8(4); found_one = true;
        elseif (max_scan >= uint8(6)) && (bitand(top15, uint16(512)) ~= uint16(0))
            q_cnt = uint8(5); found_one = true;
        elseif (max_scan >= uint8(7)) && (bitand(top15, uint16(256)) ~= uint16(0))
            q_cnt = uint8(6); found_one = true;
        elseif (max_scan >= uint8(8)) && (bitand(top15, uint16(128)) ~= uint16(0))
            q_cnt = uint8(7); found_one = true;
        elseif (max_scan >= uint8(9)) && (bitand(top15, uint16(64)) ~= uint16(0))
            q_cnt = uint8(8); found_one = true;
        elseif (max_scan >= uint8(10)) && (bitand(top15, uint16(32)) ~= uint16(0))
            q_cnt = uint8(9); found_one = true;
        elseif (max_scan >= uint8(11)) && (bitand(top15, uint16(16)) ~= uint16(0))
            q_cnt = uint8(10); found_one = true;
        elseif (max_scan >= uint8(12)) && (bitand(top15, uint16(8)) ~= uint16(0))
            q_cnt = uint8(11); found_one = true;
        elseif (max_scan >= uint8(13)) && (bitand(top15, uint16(4)) ~= uint16(0))
            q_cnt = uint8(12); found_one = true;
        elseif (max_scan >= uint8(14)) && (bitand(top15, uint16(2)) ~= uint16(0))
            q_cnt = uint8(13); found_one = true;
        elseif (max_scan >= uint8(15)) && (bitand(top15, uint16(1)) ~= uint16(0))
            q_cnt = uint8(14); found_one = true;
        end

        % 3. Escape decode (15 zeros + '1' stop bit at bit 48 + 11-bit u at bits 47:37 = 27 bits)
        if (q_cnt == Q_MAX) && (~found_one)
            if avail_next >= uint8(27)
                stop_bit = bitand(bitshift(buf_next, -48), uint64(1)) ~= uint64(0);
                if stop_bit
                    raw_11        = bitand(bitshift(buf_next, -37), uint64(2047));
                    q_out         = Q_MAX;
                    r_out         = uint8(0);
                    u_esc_out     = uint16(raw_11);
                    is_escape_out = true;
                    valid_out     = true;

                    buf_next   = bitshift(buf_next, 27);
                    avail_next = avail_next - uint8(27);
                end
            end
        elseif found_one
            k_u8     = bitand(uint8(k_in), uint8(15));
            req_bits = q_cnt + uint8(1) + k_u8;
            if avail_next >= req_bits
                rem_val = uint8(0);
                if k_u8 > uint8(0)
                    rem_shift = int32(64) - int32(req_bits);
                    rem_mask  = bitshift(uint64(1), int32(k_u8)) - uint64(1);
                    rem_val   = uint8(bitand(bitshift(buf_next, -rem_shift), rem_mask));
                end
                q_out         = q_cnt;
                r_out         = rem_val;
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