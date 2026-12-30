function [u_hist_n, win_sum_n, k_n] = calc_rice_k_step(u_in, u_hist, win_sum)
% Bit-exact sliding-window k estimator without a 512-entry LUT.

WIN_SHIFT = int32(-3); % divide by 8
K_MAX     = uint8(8);

u_val  = bitand(uint16(u_in), uint16(2047));
oldest = bitand(uint16(u_hist(8)), uint16(2047));

% Sliding window sum (exact for 8-sample 11-bit values)
win_sum_n = uint32(win_sum) - uint32(oldest) + uint32(u_val);

% Shift register update
u_hist_n = u_hist;
u_hist_n(2:8) = bitand(uint16(u_hist(1:7)), uint16(2047));
u_hist_n(1)   = u_val;

% Saturated avg_u in [0..511]
avg_u = bitshift(win_sum_n, WIN_SHIFT);
if avg_u > uint32(511)
    avg_u = uint32(511);
end

% Priority-encode MSB in [0..8] (matches K_LUT bit-for-bit)
k_n = uint8(0);
for b = int32(8):-1:int32(0)
    if bitand(avg_u, bitshift(uint32(1), b)) ~= uint32(0)
        k_n = uint8(b);
        break;
    end
end



if k_n > K_MAX
    k_n = K_MAX;
end
end
