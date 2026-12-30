function [e_rec, u_rec, u_valid, tready_out, saw_tlast, k_used] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
% GOLOMB_RICE_DECODER_TOP  (Option B, corrected: two-stage estimator)
%
% Stage 1 (emit): unpacker -> u_unp; update win_sum/u_hist from u_unp.
% Stage 2 (next): k_next computed from REGISTERED win_sum -> k_reg FF.
% k_reg is a pure FF output; the unpacker latches it at the next stop bit.
% The priority encoder is in its own short cone (win_sum FF -> k_reg FF),
% NOT in the unpacker shifter cone. No sample lag, no timing collapse.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum
persistent k_reg
persistent k_latched_this
persistent e_reg u_reg vld_reg

if isempty(u_hist) || reset
    u_hist  = uint16(4*ones(1,8));
    win_sum = uint32(32);
    k_reg   = uint8(2);           % encoder's first k (avg=4 -> k=2)
    k_latched_this = uint8(2);
    e_reg   = int16(0);
    u_reg   = uint16(0);
    vld_reg = false;
end

% ---- Stage 1a: k_use is a REGISTER ----
k_use = k_reg;

% ---- Stage 1b: unpacker (shifter sized by k_reg FF) ----
[u_unp, vld_unp, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_use, reset);

% ---- Stage 1c: ZigZag absorbed into output register stage ----
e_comb = unsigned_to_signed_fixpt(u_unp);

if vld_unp
    e_reg   = e_comb;
    u_reg   = u_unp;
    vld_reg = true;
    k_latched_this = k_use;
else
    vld_reg = false;
end

% ---- Stage 1d: window update ONLY (no priority encoder here) ----
if vld_unp && ~reset
    oldest  = u_hist(8);
    u_hist  = [uint16(u_unp), u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_unp);
end

% ---- Stage 2: priority encoder from REGISTERED win_sum -> k_reg FF ----
% This is its own cone: win_sum FF -> priority encoder -> k_reg FF.
% It does NOT depend on u_unp or the unpacker shifter.
avg_u = bitshift(win_sum, -3);
k_next = uint8(0);
for b = int32(8):-1:int32(0)
    if bitand(avg_u, bitshift(uint32(1), b)) ~= uint32(0)
        k_next = uint8(b);
        break;
    end
end
k_reg = k_next;   % registers every cycle; holds the correct k[N+1] after emit N

e_rec   = e_reg;
u_rec   = u_reg;
u_valid = vld_reg;
k_used  = k_latched_this;
end

function e_out = unsigned_to_signed_fixpt(u_in)
u32 = uint32(bitand(uint16(u_in), uint16(2047)));
if bitand(u32, uint32(1)) == uint32(0)
    e_out = int16(bitshift(u32, -1));
else
    e_out = int16(-int32(bitshift(u32 + uint32(1), -1)));
end
end