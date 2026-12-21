% NEURON_ROUNDTRIP_TB End-to-end test using stimulus_data.txt

% 1. Load stimulus samples (one sample per line, or whitespace-delimited)
x_in = load('stimulus_data.txt');
x_in = x_in(:); % Column vector
N = numel(x_in);

residual_out  = zeros(N, 1);
pred_enc_out  = zeros(N, 1);
x_rec_out     = zeros(N, 1);
pred_dec_out  = zeros(N, 1);

% 2. Run predictor -> decompressor sample-by-sample (II = 1)
for k = 1:N
    reset_flag = (k == 1); % Assert reset on first sample

    [res_k, pred_enc_k] = neuron_predictor(x_in(k), reset_flag);
    [x_rec_k, pred_dec_k] = neuron_decompressor(res_k, pred_enc_k, reset_flag);

    residual_out(k) = res_k;
    pred_enc_out(k) = pred_enc_k;
    x_rec_out(k)    = x_rec_k;
    pred_dec_out(k) = pred_dec_k;
end

% 3. Find pipeline lag where x_rec first becomes non-zero / valid
% (For a non-zero stimulus after reset, first non-zero x_rec marks latency offset)
first_valid = find(x_rec_out ~= 0, 1, 'first');
if isempty(first_valid)
    first_valid = 1;
end

% Shift reconstructed signal back by (first_valid - 1) to align with x_in(1:end-lag)
lag = first_valid - 1;
valid_len = N - lag;

x_ref     = x_in(1:valid_len);
x_rec_al  = x_rec_out(first_valid:end);
max_err   = max(abs(x_rec_al - x_ref));

fprintf('Detected pipeline lag: %d samples\n', lag);
fprintf('Max round-trip reconstruction error (after lag): %g\n', max_err);
fprintf('Input peak-to-peak: %g | Residual peak-to-peak: %g\n', ...
    max(x_in) - min(x_in), max(residual_out) - min(residual_out));

% 4. Plot aligned reconstruction and residual
figure;
subplot(2,1,1);
plot(x_ref, 'DisplayName', 'x\_in (aligned)'); hold on;
plot(x_rec_al, '--', 'DisplayName', 'x\_rec (shifted)');
legend('Location', 'best');
title('Round-Trip Reconstruction Check');
xlabel('Sample'); ylabel('Amplitude');

subplot(2,1,2);
plot(residual_out);
title('Predictor Residual');
xlabel('Sample'); ylabel('Residual');