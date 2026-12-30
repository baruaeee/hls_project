function [x_rec, x_valid, tready_out, saw_tlast_out] = ...
    decompressor_system_top(tdata_in, tvalid_in, tlast_in, reset_rsvd)
%#codegen
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent e_q vld_q last_q pred_q
if isempty(e_q) || logical(reset_rsvd)
    e_q    = int16(0);
    vld_q  = false;
    last_q = false;
    pred_q = 0.0;
end

% Stage 1: Fragile Golomb-Rice signed decoder (untouched)
[e_rec, e_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_signed_top( ...
    tdata_in, tvalid_in, tlast_in, reset_rsvd);

% Stage 2: Gated LMS decompressor using internal feedback prediction
x_rec   = int16(0);
x_valid = false;
if vld_q && ~logical(reset_rsvd)
    [x_rec_d, pred_next] = neuron_decompressor(double(e_q), pred_q, false);
    x_rec   = int16(x_rec_d);
    pred_q  = pred_next;
    x_valid = true;
end

% 1-cycle boundary registers (isolates Stage 1 timing)
e_q           = e_rec;
vld_q         = logical(e_valid);
last_q        = logical(saw_tlast);
saw_tlast_out = last_q;
end
