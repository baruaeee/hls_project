function [q_out, r_out, is_escape_out, u_esc_out, consume_bits, valid_out] = ...
    stage3_decode(win32_in, avail_in, q_cnt, found_one, is_escape_cand, k_in, in_valid)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

Q_MAX = uint8(15);
win_u32 = uint32(win32_in);
avail_u8 = uint8(avail_in);
k_val = bitand(uint8(k_in), uint8(15));

q_out = uint8(0);
r_out = uint8(0);
is_escape_out = false;
u_esc_out = uint16(0);
consume_bits = uint8(0);
valid_out = false;

if logical(in_valid)
    if logical(is_escape_cand)
        if avail_u8 >= uint8(27)
            stop_bit = bitand(bitshift(win_u32, -int32(16)), uint32(1));
            if stop_bit == uint32(1)
                raw11 = bitand(bitshift(win_u32, -int32(5)), uint32(2047));
                q_out = Q_MAX;
                u_esc_out = uint16(raw11);
                is_escape_out = true;
                consume_bits = uint8(27);
                valid_out = true;
            end
        end
    elseif logical(found_one)
        req = q_cnt + uint8(1) + k_val;
        if avail_u8 >= req
            rem_val = uint8(0);
            if k_val > uint8(0)
                mask = bitshift(uint32(1), uint32(k_val)) - uint32(1);
                rem_val = uint8(bitand( ...
                    bitshift(win_u32, -int32(32 - int32(req))), mask));
            end
            q_out = q_cnt;
            r_out = rem_val;
            consume_bits = req;
            valid_out = true;
        end
    end
end
end