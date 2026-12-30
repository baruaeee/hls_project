function [x_rec_out, pred_out, x_valid, tready_out, saw_tlast_out] = ...
    full_decoder_with_neuron_top(tdata_in, tvalid_in, tlast_in, pred_in, reset)
%#codegen
% FULL_DECODER_WITH_NEURON_TOP Connects the untouched Golomb-Rice decoder
% (golomb_rice_decoder_signed_top) to neuron_decompressor across a 1-cycle
% pipeline register to preserve 100 MHz timing slack on Zynq-7010.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent e_q vld_q last_q pred_q
if isempty(e_q) || logical(reset)
    e_q    = int16(0);
    vld_q  = false;
    last_q = false;
    pred_q = 0;
end

% 1. Untouched decoder stage (preserves 8.914 ns / 0.59 ns slack)[cite: 14]
[e_raw, e_vld, tready_out, saw_last_raw] = ...
    golomb_rice_decoder_signed_top(tdata_in, tvalid_in, tlast_in, reset);

% 2. Registered handoff into neuron_decompressor
x_rec_out     = int16(0);
pred_out      = 0;
x_valid       = false;
saw_tlast_out = last_q;

if vld_q
    [x_d, p_d] = neuron_decompressor(double(e_q), double(pred_q), logical(reset));
    x_rec_out = int16(x_d);
    pred_out  = p_d;
    x_valid   = true;
end

% Commit inter-stage registers (breaks timing chain)
e_q    = int16(e_raw);
vld_q  = logical(e_vld);
last_q = logical(saw_last_raw);
pred_q = pred_in;
end
