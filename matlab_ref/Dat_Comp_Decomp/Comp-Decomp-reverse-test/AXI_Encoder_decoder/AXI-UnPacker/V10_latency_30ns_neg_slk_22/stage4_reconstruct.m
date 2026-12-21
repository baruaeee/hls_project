function [u_out, u_valid] = ...
    stage4_reconstruct(q_in, r_in, is_escape_in, u_esc_in, k_in, valid_in)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

if logical(valid_in)
    if logical(is_escape_in)
        u_out = bitand(uint16(u_esc_in), uint16(2047));
    else
        k_s = bitand(uint16(k_in), uint16(15));
        u_out = bitor(bitshift(uint16(q_in), int32(k_s)), uint16(r_in));
    end
    u_valid = true;
else
    u_out = uint16(0);
    u_valid = false;
end
end