function [e_rec, u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum e_reg
if isempty(u_hist) || reset
    u_hist  = uint16(4*ones(1,8));
    win_sum = uint32(32);
    e_reg   = int16(0);
end

% ---- comb k from REGISTERED state ----
avg_u = bitshift(win_sum, -3);
k_use = uint8(0);
for b = int32(8):-1:int32(0)
    if bitand(avg_u, bitshift(uint32(1), b)) ~= uint32(0)
        k_use = uint8(b);
        break;
    end
end

% ---- unpacker ----
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_use, reset);

% ---- estimator update stays strictly on u_rec / u_valid ----
if u_valid && ~reset
    oldest  = u_hist(8);
    u_hist  = [uint16(u_rec), u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_rec);
    e_reg   = unsigned_to_signed_fixpt(u_rec);
end

e_rec = e_reg;
end

function e_out = unsigned_to_signed_fixpt(u_in)
%#codegen
u16  = bitand(uint16(u_in), uint16(2047));
lsb  = bitand(u16, uint16(1));
half = bitshift(u16, -1);
mask = int16(0) - int16(lsb);
e_out = bitxor(int16(half), mask);
end
