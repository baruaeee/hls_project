function [e_rec, u_rec, u_valid, tready_out, saw_tlast, k_used] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
% GOLOMB_RICE_DECODER_TOP  (Option A: combinational k_use from registered window)
%
% k_use is combinational from the REGISTERED window state (win_sum). The
% window registers on the emit edge, so k_use for sample N is computed from
% u[1..N-1] — exactly the encoder's compute-first rule. One register stage
% total, so no sample-lag. (Timing: the k priority encoder sits in the same
% cone as the unpacker shifter; if slack is negative, move to Option B.)
%
% k_used is a diagnostic tap: the k value that was in effect for the sample
% being emitted this cycle. Drop it from the port list for synthesis.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum
persistent k_latched_this
persistent e_reg u_reg vld_reg

if isempty(u_hist) || reset
    u_hist  = uint16(4*ones(1,8));   % window fill = 4 -> win_sum = 32 -> k = 2
    win_sum = uint32(32);
    k_latched_this = uint8(2);
    e_reg   = int16(0);
    u_reg   = uint16(0);
    vld_reg = false;
end

% ---- k_use: combinational from REGISTERED win_sum (one-sample pipeline) ----
avg_u = bitshift(win_sum, -3);       % floor(win_sum / 8)
k_use = uint8(0);
for b = int32(8):-1:int32(0)
    if bitand(avg_u, bitshift(uint32(1), b)) ~= uint32(0)
        k_use = uint8(b);
        break;
    end
end

% ---- unpacker: latches k_use at each stop bit ----
[u_unp, vld_unp, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_use, reset);

% ---- inverse ZigZag absorbed into output register stage ----
e_comb = unsigned_to_signed_fixpt(u_unp);

if vld_unp
    e_reg   = e_comb;
    u_reg   = u_unp;
    vld_reg = true;
    k_latched_this = k_use;   % diagnostic: k used for this sample
else
    vld_reg = false;
end

% ---- estimator state update ONLY on emit ----
% Uses u_unp at the emit edge; win_sum registers here, so k_use for the
% NEXT sample is combinational from the NEW state. Compute-first ordering
% is preserved because k_use was read above, before this update.
if vld_unp && ~reset
    oldest  = u_hist(8);
    u_hist  = [uint16(u_unp), u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_unp);
end

% ---- outputs are pure registers ----
e_rec   = e_reg;
u_rec   = u_reg;
u_valid = vld_reg;
k_used  = k_latched_this;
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