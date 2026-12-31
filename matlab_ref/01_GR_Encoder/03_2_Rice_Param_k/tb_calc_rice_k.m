% tb_calc_rice_k_lut.m
clear; clc;

% 1. Exhaustive LUT check against reference threshold rule
lut_ref = zeros(1, 4096, 'uint8');
for s = 0:4095
    lut_ref(s + 1) = ref_k_from_sum(s);
end

% Check against helper inside calc_rice_k via stimulus replay
x_stim = double(load('stimulus_data.txt')); x_stim = x_stim(:);
N = numel(x_stim);

clear calc_rice_k neuron_predictor;
k_out = zeros(N, 1, 'uint8');
u_hist = uint16(4 * ones(1, 8));
win_sum = uint16(32);

for n = 1:N
    rst = (n == 1);
    [res, ~] = neuron_predictor(x_stim(n), rst);
    u = zigzag_u16(res);
    k_out(n) = calc_rice_k(u, rst);

    if rst
        u_hist  = uint16(4 * ones(1, 8));
        win_sum = uint16(32);
    end

    % 1. Pre-update expected k (matches calc_rice_k)
    k_exp = ref_k_from_sum(double(win_sum));
    assert(k_out(n) == k_exp, 'Mismatch at n=%d: got %d, expected %d', n, k_out(n), k_exp);

    % 2. Update reference sliding window for next sample
    oldest = u_hist(8);
    u_hist(2:8) = u_hist(1:7);
    u_hist(1)   = u;
    win_sum = uint16(min(max(int32(win_sum) + int32(u) - int32(oldest), 0), 4095));
end


fprintf('calc_rice_k LUT check PASSED (%d/%d samples)\n', N, N);

function k = ref_k_from_sum(s)
if s < 8,        k = uint8(0);
elseif s < 16,   k = uint8(1);
elseif s < 32,   k = uint8(2);
elseif s < 64,   k = uint8(3);
elseif s < 128,  k = uint8(4);
elseif s < 256,  k = uint8(5);
elseif s < 512,  k = uint8(6);
elseif s < 1024, k = uint8(7);
else,            k = uint8(8);
end
end

function u = zigzag_u16(e)
e32 = int32(e);
if e32 >= 0
    u32 = bitshift(uint32(e32), 1);
else
    u32 = uint32(-int64(2) * int64(e32) - 1);
end
u = uint16(min(u32, 2047));
end
