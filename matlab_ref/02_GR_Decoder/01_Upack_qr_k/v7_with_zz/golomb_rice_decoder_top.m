function [u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
% Boundary discipline: the ONLY state crossing the unpack<->estimator
% boundary is the window (win_sum, u_hist). k is comb from that state.
% Safe: the unpacker reads k_in only at a stop bit, which is always
% >= 1 cycle after the previous emit (win_sum registers AT the emit).
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum
if isempty(u_hist) || reset
    u_hist  = uint16(4*ones(1,8));   % 11-bit values, uint16 headroom
    win_sum = uint32(32);            % 8*4
end

% ---- comb k from REGISTERED state (off the emit path entirely) ----
avg_u = bitshift(win_sum, -3);       % floor(win_sum/8)
k_use = uint8(0);
for b = 8:-1:0
    if bitget(avg_u, b+1) ~= 0
        k_use = uint8(b);
        break;
    end
end

% ---- unpacker: latches k_use at each stop bit (k_in consumed there) ----
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_use, reset);

% ---- estimator state update ONLY on emit; single add on the path ----
if u_valid && ~reset
    oldest  = u_hist(8);
    u_hist  = [uint16(u_rec), u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_rec);
end

end