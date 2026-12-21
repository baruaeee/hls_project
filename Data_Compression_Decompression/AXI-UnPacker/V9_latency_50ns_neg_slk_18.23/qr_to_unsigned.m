function [u_rec, u_valid] = qr_to_unsigned(q_in, r_in, u_esc_in, is_escape_in, k_in, valid_in)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");
k_shift = bitand(uint16(k_in), uint16(15));
if logical(is_escape_in)
    u_rec = bitand(uint16(u_esc_in), uint16(2047));
else
    u_rec = bitor(bitshift(uint16(q_in), int32(k_shift)), uint16(r_in));
end
u_valid = logical(valid_in);
end
