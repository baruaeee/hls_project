% check_before_blind_rewrite.m
% Pre-rewrite isolation checks:
%   1) neuron_predictor internal residual vs lag-aligned prediction
%   2) Frozen-weight (non-adapting) blind predictor -> decompressor check
%   3) Vector-lineage parity against residuals_data.txt

clear; clc;

x_stim = double(load('stimulus_data.txt')); x_stim = x_stim(:);
N      = numel(x_stim);

has_res_ref = (exist('residuals_data.txt', 'file') == 2);
if has_res_ref
    res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
end

% --- Check 1: neuron_predictor standalone self-consistency ---
clear neuron_predictor;
res_enc  = zeros(N, 1);
pred_enc = zeros(N, 1);
for k = 1:N
    [res_enc(k), pred_enc(k)] = neuron_predictor(x_stim(k), k == 1);
end

best_lag = 0;
best_err = inf;
for lag = 0:12
    idx_x = (1 + lag):N;
    idx_p = 1:(N - lag);
    err = max(abs(res_enc(idx_x) - (x_stim(idx_x) - pred_enc(idx_p))));
    if err < best_err
        best_err = err;
        best_lag = lag;
    end
end
fprintf('[Check 1: Predictor self-check] best_lag=%d, max|res_enc - (x - pred_lag)|=%g\n', ...
    best_lag, best_err);

% --- Check 2: Frozen-weight blind baseline (no LMS adaptation) ---
NUM_TAPS  = 4;
SCALE_UP  = 4096;
INV_SCALE = 1 / 4096;

% Encoder side (frozen w=[SCALE_UP, 0, 0, 0], b=0)
w_f = [SCALE_UP; 0; 0; 0];
b_f = 0;
hist_enc = zeros(NUM_TAPS, 1);
res_f = zeros(N, 1);
for k = 1:N
    pred_f = floor((b_f + sum(hist_enc .* w_f)) * INV_SCALE);
    res_f(k) = x_stim(k) - pred_f;
    hist_enc = [x_stim(k); hist_enc(1:NUM_TAPS-1)];
end

% Blind decoder side (frozen weights, NO side-channel prediction)
hist_dec = zeros(NUM_TAPS, 1);
x_rec_f  = zeros(N, 1);
for k = 1:N
    pred_f = floor((b_f + sum(hist_dec .* w_f)) * INV_SCALE);
    x_rec_f(k) = pred_f + res_f(k);
    hist_dec = [x_rec_f(k); hist_dec(1:NUM_TAPS-1)];
end
fprintf('[Check 2: Frozen blind baseline] max|x_rec_f - x_stim|=%g\n', ...
    max(abs(x_rec_f - x_stim)));

% --- Check 3: Vector-lineage parity vs residuals_data.txt ---
if has_res_ref
    m = min(N, numel(res_ref));
    matches = sum(res_enc(1:m) == res_ref(1:m));
    first_bad = find(res_enc(1:m) ~= res_ref(1:m), 1, 'first');
    fprintf('[Check 3: Lineage vs residuals_data.txt] match=%d/%d, first_diff=%d\n', ...
        matches, m, first_bad);
end
