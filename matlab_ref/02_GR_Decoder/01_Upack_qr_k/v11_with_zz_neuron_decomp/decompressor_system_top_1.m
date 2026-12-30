function [x_rec, x_valid, tready_out, saw_tlast_out] = ...
    decompressor_system_top(tdata_in, tvalid_in, tlast_in, reset_rsvd)
%#codegen
% DECOMPRESSOR_SYSTEM_TOP Top-level decoder + LMS decompressor wrapper.
% Keeps golomb_rice_decoder_signed_top untouched behind a 1-cycle boundary
% register so its 8.914 ns timing path stays isolated.
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent e_q vld_q last_q
if isempty(e_q) || logical(reset_rsvd)
    e_q    = int16(0);
    vld_q  = false;
    last_q = false;
end

% Stage 1: Fragile Golomb-Rice signed decoder (untouched)
[e_rec, e_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_signed_top( ...
    tdata_in, tvalid_in, tlast_in, reset_rsvd);

% Stage 2: Gated LMS decompressor (off the unpacker critical path)
x_rec   = int16(0);
x_valid = false;
if vld_q && ~logical(reset_rsvd)
    [x_rec_d, ~] = neuron_decompressor(double(e_q), 0.0, false);
    x_rec   = int16(x_rec_d);
    x_valid = true;
end

% 1-cycle boundary registers (isolates Stage 1 timing)
e_q           = e_rec;
vld_q         = logical(e_valid);
last_q        = logical(saw_tlast);
saw_tlast_out = last_q;
end
