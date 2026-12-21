% NEURON_CODEC_TB End-to-end round-trip testbench for neuron_predictor and neuron_decompressor.
% Measures pipeline latency, aligns signals for plotting, verifies lossless reconstruction,
% and reports residual energy / compression ratio metrics.

clear; clc; close all;

%% 1. Generate or Load Test Signal (11-bit signed range [-1024, 1023])
N = 512;
t = (0:N-1)';

% Composite test signal: chirp/sine + ramp + step edge + noise
x_in = round( ...
    350 * sin(2*pi*0.015*t + 0.0001*(t.^2)) + ...
    120 * sawtooth(2*pi*0.005*t, 0.5) + ...
    200 * (t >= 200) - 150 * (t >= 380) + ...
    12 * randn(N, 1) );
x_in = max(min(x_in, 1023), -1024);

%% 2. Measure Pipeline Latency Using a Unit Impulse After Reset
impulse_len = 32;
imp_in = zeros(impulse_len, 1);
imp_in(2) = 100; % Sample 1 is reset, sample 2 is impulse

neuron_predictor(0, true);
imp_res  = zeros(impulse_len, 1);
imp_pred = zeros(impulse_len, 1);
for k = 1:impulse_len
    rst = (k == 1);
    [imp_res(k), imp_pred(k)] = neuron_predictor(imp_in(k), rst);
end

% In neuron_predictor: residual = x_for_res_reg - predicted;
% When x_in is non-zero at step k, it appears in residual at k + lat_res
% and in predicted at k + lat_pred.
idx_res  = find(imp_res ~= 0, 1, 'first');
idx_pred = find(imp_pred ~= 0, 1, 'first');
lat_res  = idx_res - 2;
lat_pred = idx_pred - 2;

fprintf('Measured predictor latency -> residual: %d cycles, predicted: %d cycles\n', ...
    lat_res, lat_pred);

%% 3. Run Predictor -> Decompressor Round-Trip
neuron_predictor(0, true);
neuron_decompressor(0, 0, true);

res_out       = zeros(N, 1);
pred_enc_out  = zeros(N, 1);
x_rec_out     = zeros(N, 1);
pred_dec_out  = zeros(N, 1);

for k = 1:N
    rst = (k == 1);
    [res_out(k), pred_enc_out(k)] = neuron_predictor(x_in(k), rst);
    [x_rec_out(k), pred_dec_out(k)] = neuron_decompressor(res_out(k), pred_enc_out(k), rst);
end

%% 4. Verify Lossless Reconstruction & Metrics (After Pipeline Settling)
warmup = max([lat_res, lat_pred, 8]) + 2;
valid_idx = warmup:N;

% Because decompressor also pipelines reconstruction, check alignment across lag
best_lag = 0;
best_err = inf;
for lag = 0:16
    if (1 + lag) <= N
        err = max(abs(x_rec_out((1+lag):N) - x_in(1:(N-lag))));
        if err < best_err
            best_err = err;
            best_lag = lag;
        end
    end
end

fprintf('Best reconstruction lag: %d cycles, max abs error (all samples after lag): %g\n', ...
    best_lag, best_err);

if best_lag < N
    rec_valid = (warmup + best_lag):N;
    ref_valid = rec_valid - best_lag;
    max_rec_err = max(abs(x_rec_out(rec_valid) - x_in(ref_valid)));
    pred_match_err = max(abs(pred_dec_out(rec_valid) - pred_enc_out(rec_valid)));
    fprintf('Settled max |x_rec - x_in|: %g\n', max_rec_err);
    fprintf('Settled max |pred_dec - pred_enc|: %g\n', pred_match_err);
end

% Residual energy & simple bit-width / compression ratio estimate (11-bit input)
raw_bits = numel(valid_idx) * 11;
res_valid_vals = res_out(valid_idx);
if any(res_valid_vals ~= 0)
    max_res_abs = max(abs(res_valid_vals));
    needed_res_bits = ceil(log2(max_res_abs + 1)) + 1; % signed bits
else
    needed_res_bits = 1;
end
est_cr = raw_bits / (numel(valid_idx) * needed_res_bits);
rms_in  = rms(double(x_in(valid_idx)));
rms_res = rms(double(res_valid_vals));
fprintf('Settled RMS input: %.2f, RMS residual: %.2f, est. fixed-width CR: %.2fx (%d bits/sample)\n', ...
    rms_in, rms_res, est_cr, needed_res_bits);

%% 5. Plot Latency-Aligned Comparison
figure('Name', 'Neuron Codec Round-Trip', 'Color', 'w');

subplot(2,1,1);
hold on; grid on;
if lat_pred > 0 && (1 + lat_pred) <= N
    plot(1:(N-lat_pred), x_in(1:(N-lat_pred)), 'k-', 'LineWidth', 1.3, 'DisplayName', 'x\_in (aligned)');
    plot(1:(N-lat_pred), pred_enc_out((1+lat_pred):N), 'b--', 'LineWidth', 1.2, 'DisplayName', sprintf('predicted (shifted -%d cyc)', lat_pred));
else
    plot(x_in, 'k-', 'LineWidth', 1.3, 'DisplayName', 'x\_in');
    plot(pred_enc_out, 'b--', 'LineWidth', 1.2, 'DisplayName', 'predicted');
end
if (best_lag + 1) <= N
    plot(1:(N-best_lag), x_rec_out((1+best_lag):N), 'r:', 'LineWidth', 1.5, 'DisplayName', sprintf('x\\_rec (shifted -%d cyc)', best_lag));
end
title('Input vs. Latency-Aligned Predicted & Reconstructed Signal');
xlabel('Aligned Sample Index');
ylabel('Amplitude');
legend('Location', 'best');

subplot(2,1,2);
hold on; grid on;
plot(res_out, 'm-', 'LineWidth', 1.1, 'DisplayName', 'residual');
if (best_lag + 1) <= N
    plot(1:(N-best_lag), x_in(1:(N-best_lag)) - x_rec_out((1+best_lag):N), 'c-', 'LineWidth', 1.0, 'DisplayName', 'reconstruction diff');
end
title('Prediction Residual & Round-Trip Difference');
xlabel('Sample Index');
ylabel('Amplitude');
legend('Location', 'best');