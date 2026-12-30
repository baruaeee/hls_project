function k_out = calc_rice_k_dec(u_in, valid_in, reset)
% CALC_RICE_K_DEC Backward-adaptive Golomb-Rice parameter estimator (decoder).
% UPDATES the sliding window FIRST, then computes k from the UPDATED window.
% This matches the encoder's k sequence: k_reg after sample N's u_valid
% equals k for sample N+1.

WIN_SIZE = 8;
INV_WIN  = 1/8;
K_MAX    = 8;

persistent u_hist win_sum;

if isempty(u_hist) || logical(reset)
    u_hist  = repmat(4, WIN_SIZE, 1);
    win_sum = 4 * WIN_SIZE;
end

u_val = double(u_in);

% --- 1. UPDATE sliding window FIRST (only on valid_in) ---
if logical(valid_in)
    oldest  = u_hist(WIN_SIZE);
    win_sum = win_sum + u_val - oldest;

    coder.hdl.loopspec('unroll');
    for i = WIN_SIZE:-1:2
        u_hist(i) = u_hist(i-1);
    end
    u_hist(1) = u_val;
end

% --- 2. Compute k from the UPDATED window ---
avg_u = floor(win_sum * INV_WIN);

if avg_u >= 256
    k_out = uint8(8);
elseif avg_u >= 128
    k_out = uint8(7);
elseif avg_u >= 64
    k_out = uint8(6);
elseif avg_u >= 32
    k_out = uint8(5);
elseif avg_u >= 16
    k_out = uint8(4);
elseif avg_u >= 8
    k_out = uint8(3);
elseif avg_u >= 4
    k_out = uint8(2);
elseif avg_u >= 2
    k_out = uint8(1);
else
    k_out = uint8(0);
end

if k_out > uint8(K_MAX)
    k_out = uint8(K_MAX);
end
end