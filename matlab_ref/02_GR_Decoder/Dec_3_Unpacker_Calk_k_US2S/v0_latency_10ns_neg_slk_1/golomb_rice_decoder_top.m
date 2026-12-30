function [e_out, u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum e_reg
if isempty(u_hist) || reset
    u_hist  = uint16(4*ones(1,8));
    win_sum = uint32(32);
    e_reg   = int16(0);
end

% comb k from registered state (unchanged)
avg_u = bitshift(win_sum, -3);
k_use = uint8(0);
for b = 8:-1:0
    if bitget(avg_u, b+1) ~= 0
        k_use = uint8(b);
        break;
    end
end

% unpacker
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_use, reset);

% estimator state update (unchanged)
if u_valid && ~reset
    oldest  = u_hist(8);
    u_hist  = [uint16(u_rec), u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_rec);
end

% ---- e: REGISTERED, update only on emit ----
e_out = e_reg;                          % drive the registered value FIRST
if u_valid && ~reset
    e_reg = unsigned_to_signed(u_rec);  % then update
end
end