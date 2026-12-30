function [u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
% GOLOMB_RICE_DECODER_TOP Top-level Golomb-Rice decoder.
% Wires the bit-serial unpacker with the backward-adaptive k estimator.
%
% Interface:
%   Inputs:  tdata_in (uint32), tvalid_in (logical),
%            tlast_in (logical), reset (logical)
%   Outputs: u_rec (uint16), u_valid (logical),
%            tready_out (logical), saw_tlast (logical)

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

% 1) Read current k (Q output of calc_rice_k's k_reg).
%    u_valid=false ensures no state update here.
%    reset is passed so calc_rice_k resets its state if reset is asserted.
k_curr = calc_rice_k(uint16(0), false, reset);

% 2) Run the bit-serial unpacker with the current k.
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial( ...
    tdata_in, tvalid_in, tlast_in, k_curr, reset);

% 3) Feed the decoded sample back into the k estimator.
%    calc_rice_k internally checks u_valid, so this guard is defensive.
%    The !reset guard ensures reset takes priority over any emission.
if logical(u_valid) && ~logical(reset)
    calc_rice_k(u_rec, true, false);
end
end