function [e_rec, u_rec, u_valid, tready_out, saw_tlast] = ...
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
for b = int32(8):-1:int32(0)
    if bitand(avg_u, bitshift(uint32(1), b)) ~= uint32(0)
        k_use = uint8(b);
        break;
    end
end

% ---- unpacker: latches k_use at each stop bit (k_in consumed there) ----
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_use, reset);

% ---- inverse ZigZag: unsigned residual -> signed residual ----
e_rec = unsigned_to_signed_fixpt(u_rec);

% ---- estimator state update ONLY on emit; single add on the path ----
if u_valid && ~reset
    oldest  = u_hist(8);
    u_hist  = [uint16(u_rec), u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_rec);
end

end

function e_out = unsigned_to_signed_fixpt(u_in)
% Codegen-safe inverse ZigZag for uint16 unsigned residuals (0..2047 -> -1024..1023).
u32 = uint32(bitand(uint16(u_in), uint16(2047)));
if bitand(u32, uint32(1)) == uint32(0)
    e_out = int16(bitshift(u32, -1));
else
    e_out = int16(-int32(bitshift(u32 + uint32(1), -1)));
end
end
