function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_top(tdata_in, tvalid_in, tlast_in, k_in, reset)
persistent c_bits c_valid;
if isempty(c_bits) || reset
    c_bits  = uint8(0);
    c_valid = false;
end
[top32, avail, tready_out, saw_tlast] = axi_bit_reservoir( ...
    tdata_in, tvalid_in, tlast_in, c_bits, c_valid, reset);
[q_cnt, found_one, is_esc_cand, win32_q, avail_q] = unary_lzc_scan(top32, avail);
[q_o, r_o, u_esc_o, is_esc_o, v_o, c_bits, c_valid] = codeword_extractor( ...
    win32_q, avail_q, q_cnt, found_one, is_esc_cand, k_in);
[u_rec, u_valid] = qr_to_unsigned(q_o, r_o, u_esc_o, is_esc_o, k_in, v_o);
end
