function [residual, u_out, k_out, q_out, r_out, escape_out, predicted] = ...
    stage_b_predictor_qr(x_in, reset)
%#codegen
% STAGE_B_PREDICTOR_QR Integrates neuron_predictor -> signed_to_unsigned ->
% calc_rice_k -> split_quotient_remainder with bounded k adjustment and
% single-domain integer/fixed-point quotient/remainder handling.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

rst = logical(reset);

Q_MAX       = uint16(255);
K_MAX       = uint8(8);      % Matches split_quotient_remainder (0..8)
Q_ESCAPE_TH = uint16(15);

% Stage A: LMS predictor + ZigZag mapping
[residual, predicted] = neuron_predictor(x_in, rst);
u_vec = signed_to_unsigned(residual);
u_out = uint16(u_vec(1));

% Stage B: Backward-adaptive k from history window
k_base = uint8(calc_rice_k(u_out, rst));
if k_base > K_MAX
    k_base = K_MAX;
end

% Bounded k adjustment (fixed trip count, pure uint16/uint8)
k_adj = k_base;
for iter = 1:4
    q_try = shift_right_u16(u_out, k_adj);
    if (q_try > Q_MAX) && (k_adj < K_MAX)
        k_adj = k_adj + uint8(1);
    end
end

% Compute quotient/remainder using adjusted k
[q_raw, r_raw] = split_quotient_remainder(u_out, k_adj);
q_u16 = uint16(q_raw);
r_u16 = uint16(r_raw);

escape_out = (q_u16 >= Q_ESCAPE_TH) || (q_u16 > Q_MAX);

if q_u16 > Q_MAX
    q_out = uint8(Q_MAX);
else
    q_out = uint8(q_u16);
end

% Keep remainder strictly consistent with k_adj (no double/fi bounce)
r_mask = mask_for_k_u16(k_adj);
r_calc = bitand(u_out, r_mask);
if (k_adj == k_base) && (r_u16 <= r_mask)
    r_out = r_u16;
else
    r_out = r_calc;
end

k_out = k_adj;
end

function y = shift_right_u16(x, k)
switch uint8(k)
    case 0, y = x;
    case 1, y = bitshift(x, -1);
    case 2, y = bitshift(x, -2);
    case 3, y = bitshift(x, -3);
    case 4, y = bitshift(x, -4);
    case 5, y = bitshift(x, -5);
    case 6, y = bitshift(x, -6);
    case 7, y = bitshift(x, -7);
    otherwise, y = bitshift(x, -8);
end
end

function m = mask_for_k_u16(k)
switch uint8(k)
    case 0, m = uint16(0);
    case 1, m = uint16(1);
    case 2, m = uint16(3);
    case 3, m = uint16(7);
    case 4, m = uint16(15);
    case 5, m = uint16(31);
    case 6, m = uint16(63);
    case 7, m = uint16(127);
    otherwise, m = uint16(255);
end
end
