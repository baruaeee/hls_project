% verify_blind_decompressor.m
clear; clc;

x_stim  = double(load('stimulus_data.txt'));  x_stim  = x_stim(:);
res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
N = numel(x_stim);

clear neuron_predictor neuron_decompressor_blind;

res_enc  = zeros(N, 1);
pred_enc = zeros(N, 1);
x_rec    = zeros(N, 1);
pred_dec = zeros(N, 1);

for k = 1:N
    rst = (k == 1);
    [res_enc(k), pred_enc(k)] = neuron_predictor(x_stim(k), rst);
    [x_rec(k), pred_dec(k)]   = neuron_decompressor_blind(res_enc(k), rst);
end

res_match = sum(res_enc == res_ref);
fprintf('Residual match vs residuals_data.txt : %d/%d\n', res_match, N);
fprintf('Max |pred_dec - pred_enc|            : %g\n', max(abs(pred_dec - pred_enc)));

first_nz = find(x_rec ~= 0, 1, 'first');
if isempty(first_nz), first_nz = 1; end
lag = first_nz - 1;
cmp_len = min(N - lag, N);
rec_err = abs(x_rec(lag+1:lag+cmp_len) - x_stim(1:cmp_len));

fprintf('Lag=%d | cmp_len=%d | max_rec_err=%g | mean_rec_err=%g\n', ...
    lag, cmp_len, max(rec_err), mean(rec_err));

if res_match < N
    warning('On-disk residuals_data.txt / compressed_stream.txt do NOT match neuron_predictor.m. Re-baseline vectors before final GR+LMS sign-off.');
end
