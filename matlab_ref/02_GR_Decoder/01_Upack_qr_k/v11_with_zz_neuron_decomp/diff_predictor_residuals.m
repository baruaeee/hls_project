% diff_predictor_residuals.m
% Pinpoints where neuron_predictor diverges from residuals_data.txt.

clear; clc;

x_stim  = double(load('stimulus_data.txt'));  x_stim  = x_stim(:);
res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
N = min(numel(x_stim), numel(res_ref));

clear neuron_predictor;
res_enc  = zeros(N, 1);
pred_enc = zeros(N, 1);

for k = 1:N
    [res_enc(k), pred_enc(k)] = neuron_predictor(x_stim(k), k == 1);
end

exact_mask = (res_enc == res_ref);
fprintf('Exact matches : %d/%d\n', sum(exact_mask), N);

first_diff = find(~exact_mask, 1, 'first');
if isempty(first_diff)
    fprintf('No differences found.\n');
    return;
end

fprintf('First mismatch: sample %d (x_stim=%.0f, pred_enc=%.0f, res_enc=%.0f, res_ref=%.0f)\n', ...
    first_diff, x_stim(first_diff), pred_enc(first_diff), res_enc(first_diff), res_ref(first_diff));

% Implied prediction that residuals_data.txt expects: res = x - pred => pred_ref = x - res_ref
pred_ref = x_stim - res_ref;
pred_diff = pred_enc - pred_ref;

idx_start = max(1, first_diff - 2);
idx_end   = min(N, first_diff + 12);

T = table((idx_start:idx_end)', x_stim(idx_start:idx_end), ...
    pred_enc(idx_start:idx_end), pred_ref(idx_start:idx_end), pred_diff(idx_start:idx_end), ...
    res_enc(idx_start:idx_end), res_ref(idx_start:idx_end), ...
    'VariableNames', {'k', 'x_stim', 'pred_enc', 'pred_ref', 'pred_diff', 'res_enc', 'res_ref'});
disp(T);
