function [tdata_out, tvalid_out, tlast_out, residual, u_out, k_out, q_out, r_out, predicted, esc_out] = ...
    golomb_rice_encoder(x_in, tlast_in, reset)
%#codegen
% GOLOMB_RICE_ENCODER Stage C top-level encoder integrating
% stage_b_predictor_qr -> golomb_rice_encode (AXI-Stream 32-bit packer).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

rst   = logical(reset);
tlast = logical(tlast_in);

% Stage A + B: Predictor, ZigZag, pre-update LUT Rice k, quotient/remainder
[residual, u_out, k_out, q_out, r_out, predicted, esc_out] = ...
    stage_b_predictor_qr(x_in, rst);

% Stage C: Variable-length Golomb-Rice + escape packer into 32-bit words
[tdata_out, tvalid_out, tlast_out] = ...
    golomb_rice_encode(q_out, r_out, k_out, u_out, tlast, rst);
end
