function [u_hist_n, win_sum_n, k_n] = calc_rice_k_step(u_in, u_hist, win_sum)
% CALC_RICE_K_STEP Stateless sliding-window k estimator with explicit types
% and flat threshold checks to avoid F2F fallback blocks.

WIN_SHIFT = int32(-3); % divide by 8
K_MAX     = uint8(8);

u_val  = bitand(uint16(u_in), uint16(2047));
oldest = bitand(uint16(u_hist(8)), uint16(2047));

% Two-stage non-ternary arithmetic (avoids wide signed/unsigned TAddSub)
sum_after_sub = uint32(win_sum) - uint32(oldest);
win_sum_n     = sum_after_sub + uint32(u_val);

% Shift history window (oldest dropped, newest at index 1)
u_hist_n = repmat(uint16(0), 1, 8);
u_hist_n(1) = u_val;
for i = 2:8
    u_hist_n(i) = bitand(uint16(u_hist(i - 1)), uint16(2047));
end

% Mean estimate via right shift
avg_u = bitshift(win_sum_n, WIN_SHIFT);

% Flat threshold comparisons (F2F-friendly)
k_n = uint8(0);
if avg_u >= uint32(2),   k_n = uint8(1); end
if avg_u >= uint32(4),   k_n = uint8(2); end
if avg_u >= uint32(8),   k_n = uint8(3); end
if avg_u >= uint32(16),  k_n = uint8(4); end
if avg_u >= uint32(32),  k_n = uint8(5); end
if avg_u >= uint32(64),  k_n = uint8(6); end
if avg_u >= uint32(128), k_n = uint8(7); end
if avg_u >= uint32(256), k_n = uint8(8); end

if k_n > K_MAX
    k_n = K_MAX;
end
end
