function [tdata_out, tvalid_out, tlast_out, residual_out, predicted_out, u_out, k_out] = ...
    golomb_rice_encoder(x_in, tvalid_in, tlast_in, reset)
%#codegen
% GOLOMB_RICE_ENCODER Combines neuron_predictor, signed_to_unsigned,
% calc_rice_k, split_quotient_remainder, and golomb_rice_encode into a
% single pipelined encoder top (II = 1), preserving the decoder-side
% 1-cycle registered boundary discipline.
%
% Naming note: top module is golomb_rice_encoder (no trailing digits or '_').

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent res_q pred_q vld_q last_q

if isempty(res_q) || logical(reset)
    res_q  = 0;
    pred_q = 0;
    vld_q  = false;
    last_q = false;
end

% Stage 1: Pipelined LMS predictor (handles its own reset & II=1)
[res_raw, pred_raw] = neuron_predictor(x_in, reset);

% Registered boundary between predictor and ZigZag/GR stages
% (breaks combinational chain and avoids host/HLS type mixing)
res_use  = res_q;
pred_use = pred_q;
vld_use  = vld_q;
last_use = last_q;

res_q  = res_raw;
pred_q = pred_raw;
vld_q  = logical(tvalid_in);
last_q = logical(tlast_in);

% Stage 2: Signed residual -> unsigned ZigZag
u_raw = signed_to_unsigned_scalar(res_use);

% Stage 3: Backward-adaptive Rice parameter k from past window
k_raw = calc_rice_k(u_raw, reset);

% Stage 4: Zero-DSP quotient/remainder split
[q_raw, r_raw] = split_quotient_remainder(u_raw, k_raw);

% Stage 5: Bit-serial/AXI 32-bit packer & tlast flush
if vld_use || last_use || logical(reset)
    [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode( ...
        q_raw, r_raw, k_raw, u_raw, last_use, reset);
else
    tdata_out  = uint32(0);
    tvalid_out = false;
    tlast_out  = false;
end

residual_out  = res_use;
predicted_out = pred_use;
u_out         = uint16(u_raw);
k_out         = uint8(k_raw);
end

function u_out = signed_to_unsigned_scalar(e_in)
% Scalar, codegen/HLS-safe ZigZag mapping (avoids dynamic logical indexing).
e32 = int32(e_in);
if e32 >= int32(0)
    u32 = bitshift(uint32(e32), 1);
else
    % -2*e - 1 in two's complement
    neg_val = -int64(2) * int64(e32) - int64(1);
    if neg_val < 0
        u32 = uint32(0);
    else
        u32 = uint32(min(neg_val, int64(intmax('uint32'))));
    end
end
u_out = uint16(min(u32, uint32(intmax('uint16'))));
end
