% verify_predictor_decompressor_equivalence.m
% Confirms that neuron_predictor and neuron_decompressor share identical
% LMS pipeline math and checks internal-state parity on stimulus_data.txt.

clear; clc;

x_stim  = double(load('stimulus_data.txt'));  x_stim  = x_stim(:);
res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
N = numel(x_stim);

% Reset persistent state in both functions before running
clear neuron_predictor neuron_decompressor;

res_enc  = zeros(N, 1);
pred_enc = zeros(N, 1);
x_rec    = zeros(N, 1);
pred_dec = zeros(N, 1);
pred_diff = zeros(N, 1);

for k = 1:N
    rst = (k == 1);
    [res_enc(k), pred_enc(k)] = neuron_predictor(x_stim(k), rst);
    [x_rec(k), pred_dec(k)]   = neuron_decompressor(res_enc(k), pred_enc(k), rst);
    pred_diff(k) = pred_dec(k) - pred_enc(k);
end

% 1. Check prediction-output equivalence between predictor and decompressor
max_pred_diff = max(abs(pred_diff));
fprintf('Max |pred_dec - pred_enc| : %g\n', max_pred_diff);

% 2. Check round-trip reconstruction after pipeline warmup lag
first_nz = find(x_rec ~= 0, 1, 'first');
if isempty(first_nz), first_nz = 1; end
lag = first_nz - 1;

cmp_len = min(N - lag, N);
x_ref = x_stim(1:cmp_len);
x_cmp = x_rec((lag + 1):(lag + cmp_len));
rec_err = abs(x_cmp - x_ref);

fprintf('Detected lag              : %d samples\n', lag);
fprintf('Compared samples          : %d\n', cmp_len);
fprintf('Max round-trip abs error  : %g\n', max(rec_err));
fprintf('Mean round-trip abs error : %g\n', mean(rec_err));

% 3. Check residual parity against residuals_data.txt (explains 7/256 vs 256/256)
m = min(N, numel(res_ref));
res_match = sum(res_enc(1:m) == res_ref(1:m));
fprintf('Residual match vs ref     : %d/%d\n', res_match, m);

% 4. Hard assertions for regression gating
assert(max_pred_diff == 0, 'Prediction outputs diverged between predictor and decompressor.');
assert(max(rec_err) == 0, 'Round-trip reconstruction error is non-zero.');

% 5. Inspect first few samples where pred_enc or res_enc differs from reference
if res_match < m
    first_bad = find(res_enc(1:m) ~= res_ref(1:m), 1, 'first');
    idx1 = max(1, first_bad - 2);
    idx2 = min(m, first_bad + 8);
    disp(table((idx1:idx2)', x_stim(idx1:idx2), pred_enc(idx1:idx2), ...
        pred_dec(idx1:idx2), res_enc(idx1:idx2), res_ref(idx1:idx2), ...
        'VariableNames', {'k', 'x_stim', 'pred_enc', 'pred_dec', 'res_enc', 'res_ref'}));
end
