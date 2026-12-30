% tb_pred_to_decomp_check.m
% Verifies neuron_predictor -> neuron_decompressor directly on stimulus_data.txt
% and checks residual agreement against residuals_data.txt.

clear; clc;

x_stim = double(load('stimulus_data.txt')); x_stim = x_stim(:);
N = numel(x_stim);

has_res_ref = (exist('residuals_data.txt', 'file') == 2);
if has_res_ref
    res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
end

clear neuron_predictor neuron_decompressor;

res_enc  = zeros(N, 1);
pred_enc = zeros(N, 1);
x_rec    = zeros(N, 1);
pred_dec = zeros(N, 1);

for k = 1:N
    rst = (k == 1);
    [res_enc(k), pred_enc(k)] = neuron_predictor(x_stim(k), rst);
    [x_rec(k), pred_dec(k)]   = neuron_decompressor(res_enc(k), pred_enc(k), rst);
end

first_nz = find(x_rec ~= 0, 1, 'first');
if isempty(first_nz), first_nz = 1; end
lag = first_nz - 1;

x_ref = x_stim(1:(N - lag));
x_cmp = x_rec(first_nz:N);
err_vec = abs(x_cmp - x_ref);

fprintf('Lag                   : %d samples\n', lag);
fprintf('Compared samples      : %d\n', numel(x_ref));
fprintf('Max abs error         : %g\n', max(err_vec));
fprintf('Mean abs error        : %g\n', mean(err_vec));

if has_res_ref
    m = min(N, numel(res_ref));
    res_matches = sum(res_enc(1:m) == res_ref(1:m));
    fprintf('Residual exact match  : %d/%d\n', res_matches, m);
end

figure('Name', 'Predictor -> Decompressor Check');
subplot(2,1,1);
plot(x_ref, 'DisplayName', 'stimulus\_data (aligned)'); hold on;
plot(x_cmp, '--', 'DisplayName', 'x\_rec (shifted)');
grid on; legend('Location', 'best');
xlabel('Sample'); ylabel('Amplitude');
title(sprintf('Reconstruction (lag=%d, max\\_err=%g)', lag, max(err_vec)));

subplot(2,1,2);
plot(err_vec);
grid on;
xlabel('Sample'); ylabel('|x\_rec - x\_in|');
title('Absolute Reconstruction Error');
