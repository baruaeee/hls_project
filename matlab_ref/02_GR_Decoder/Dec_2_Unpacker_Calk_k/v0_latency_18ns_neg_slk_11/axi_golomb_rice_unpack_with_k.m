function [u_rec, u_valid, tready_out, saw_tlast, k_used] = ...
    axi_golomb_rice_unpack_with_k(tdata_in, tvalid_in, tlast_in, reset)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent k_reg;
if isempty(k_reg) || logical(reset)
    k_reg = uint8(2);   % k(1) = 2 from initial window [4 4 4 4 4 4 4 4]
end

k_used = k_reg;   % expose for TB

[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial( ...
    tdata_in, tvalid_in, tlast_in, k_reg, reset);

k_next = calc_rice_k_dec(u_rec, u_valid, reset);
if u_valid
    k_reg = k_next;
end
end