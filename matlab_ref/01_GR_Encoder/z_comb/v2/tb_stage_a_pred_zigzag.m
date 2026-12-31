% tb_stage_a_pred_zigzag.m
clear; clc;

x_stim  = double(load('stimulus_data.txt')); x_stim = x_stim(:);
res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
N       = numel(x_stim);

clear neuron_predictor;

res_out = zeros(N, 1);
pred_out = zeros(N, 1);
u_out   = zeros(N, 1, 'uint16');

for k = 1:N
    rst = (k == 1);
    [r_k, p_k] = neuron_predictor(x_stim(k), rst);
    res_out(k)  = r_k;
    pred_out(k) = p_k;
    u_out(k)    = signed_to_unsigned_scalar(r_k);
end

% Check alignment (if neuron_predictor has pipeline lag, inspect first diff)
u_ref = signed_to_unsigned_scalar_vec(res_ref);

fprintf('Exact residual match (direct) : %d/%d (max diff=%g)\n', ...
    sum(res_out == res_ref), N, max(abs(res_out - res_ref)));
fprintf('Exact ZigZag u match (direct) : %d/%d\n', ...
    sum(u_out == u_ref), N);

% Quick lag scan (-8..+8) in case Stage A has a register offset vs residuals_data.txt
for lag = -8:8
    if lag >= 0
        m = N - lag;
        hits = sum(res_out((1+lag):N) == res_ref(1:m));
    else
        off = -lag;
        m = N - off;
        hits = sum(res_out(1:m) == res_ref((1+off):N));
    end
    if hits > 0
        fprintf('lag %+d : %d/%d\n', lag, hits, m);
    end
end

function u = signed_to_unsigned_scalar(e)
e32 = int32(e);
if e32 >= 0
    u32 = bitshift(uint32(e32), 1);
else
    u32 = uint32(-int64(2) * int64(e32) - 1);
end
u = uint16(min(u32, uint32(intmax('uint16'))));
end

function u_vec = signed_to_unsigned_scalar_vec(e_vec)
u_vec = zeros(numel(e_vec), 1, 'uint16');
for i = 1:numel(e_vec)
    u_vec(i) = signed_to_unsigned_scalar(e_vec(i));
end
end
