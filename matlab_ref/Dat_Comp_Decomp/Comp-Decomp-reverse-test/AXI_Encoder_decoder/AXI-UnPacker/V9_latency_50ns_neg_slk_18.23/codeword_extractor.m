function [q_out, r_out, u_esc_out, is_escape_out, valid_out, consume_bits, consume_valid] = ...
    codeword_extractor(win32_in, avail_in, q_cnt, found_one, is_escape_cand, k_in)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");
Q_MAX = uint8(15);
k_val = bitand(uint8(k_in), uint8(15));

q_out         = uint8(0);
r_out         = uint8(0);
u_esc_out     = uint16(0);
is_escape_out = false;
valid_out     = false;
consume_bits  = uint8(0);
consume_valid = false;

if is_escape_cand
    req_bits = uint8(27);
    if avail_in >= req_bits
        stop_bit = bitand(bitshift(win32_in, -int32(31 - 15)), uint32(1));
        if stop_bit == uint32(1)
            raw_11        = bitand(bitshift(win32_in, -int32(32 - 27)), uint32(2047));
            q_out         = Q_MAX;
            u_esc_out     = uint16(raw_11);
            is_escape_out = true;
            valid_out     = true;
            consume_bits  = req_bits;
            consume_valid = true;
        end
    end
elseif found_one
    req_bits = q_cnt + uint8(1) + k_val;
    if avail_in >= req_bits
        rem_val = uint8(0);
        if k_val > uint8(0)
            rem_mask = bitshift(uint32(1), uint32(k_val)) - uint32(1);
            rem_val  = uint8(bitand(bitshift(win32_in, -int32(32 - int32(req_bits))), rem_mask));
        end
        q_out         = q_cnt;
        r_out         = rem_val;
        valid_out     = true;
        consume_bits  = req_bits;
        consume_valid = true;
    end
end
end
