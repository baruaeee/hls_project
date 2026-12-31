function [residual, u_out, k_out, q_out, r_out, escape_out, predicted] = ...
    stage_b_predictor_qr(x_in, reset)
%#codegen
% STAGE_B_PREDICTOR_QR Integrates neuron_predictor -> signed_to_unsigned ->
% calc_rice_k -> split_quotient_remainder with bounded k adjustment to
% prevent 8-bit quotient saturation (no 32-bit packer yet).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

rst = logical(reset);

% Constants matching HLS / codec bounds
Q_MAX       = uint16(255);
K_MAX       = uint8(15);
Q_ESCAPE_TH = uint16(15);

% Stage A: LMS predictor + ZigZag mapping
[residual, predicted] = neuron_predictor(x_in, rst);
u_vec = signed_to_unsigned(residual);
u_out = uint16(min(max(double(u_vec(1)), 0), double(intmax('uint16'))));

% Stage B: Backward-adaptive k from history window
k_base = uint8(calc_rice_k(u_out, rst));

% Bounded, HLS-friendly k adjustment (max 4 shifts, fixed trip count)
k_adj = k_base;
for iter = 1:4
    shift_amt = min(uint32(k_adj), uint32(31));
    q_try = bitshift(uint32(u_out), -int32(shift_amt));
    if (q_try > uint32(Q_MAX)) && (k_adj < K_MAX)
        k_adj = k_adj + uint8(1);
    end
end

% Compute quotient/remainder using adjusted k
[q_raw, r_raw] = split_quotient_remainder(u_out, k_adj);

% Explicit quotient & remainder with saturation guards
shift_final = min(uint32(k_adj), uint32(31));
q_calc = bitshift(uint32(u_out), -int32(shift_final));
if q_raw > 0
    q_calc = max(q_calc, uint32(q_raw));
end

escape_out = (q_calc >= uint32(Q_ESCAPE_TH)) || (q_calc > uint32(Q_MAX));

q_sat = min(q_calc, uint32(Q_MAX));
q_out = uint8(q_sat);

% Recompute remainder consistently for k_adj (zero-DSP bitmask)
if k_adj >= uint8(16)
    r_calc = uint16(0);
else
    mask = bitshift(uint16(1), int32(k_adj)) - uint16(1);
    r_calc = bitand(u_out, mask);
end
if r_raw > 0 && k_adj == k_base
    r_out = uint16(min(max(double(r_raw), 0), double(intmax('uint16'))));
else
    r_out = r_calc;
end

k_out = k_adj;
end
