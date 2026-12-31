function [residual, u_out, k_out, q_out, r_out, predicted, esc_out] = ...
    stage_b_predictor_qr(x_in, reset)
%#codegen
% STAGE_B_PREDICTOR_QR Integrates neuron_predictor -> signed_to_unsigned ->
% calc_rice_k -> split_quotient_remainder (no 32-bit packer yet).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

rst = logical(reset);

% Stage A: LMS predictor + ZigZag mapping (pass residual directly)
[residual, predicted] = neuron_predictor(x_in, rst);
u_vec = signed_to_unsigned(residual);
u_out = uint16(u_vec(1));

% Stage B: Backward-adaptive k + zero-DSP quotient/remainder split
k_out = uint8(calc_rice_k(u_out, rst));
[q_raw, r_raw] = split_quotient_remainder(u_out, k_out);

% Flag escape mode before saturating q_out so large quotients are still tracked
esc_out = (q_raw >= 15);
q_out   = uint16(min(max(q_raw, 0), double(intmax('uint16'))));
r_out   = uint16(min(max(r_raw, 0), double(intmax('uint16'))));
end
