% sanity_check_e_dec_pred_enc.m
clear; clc;
x_stim = double(load('stimulus_data.txt')); x_stim = x_stim(:); N = numel(x_stim);
words  = uint32(load('compressed_stream.txt')); words = words(:);

% 1. Log pred_enc from neuron_predictor and decode e_dec from compressed_stream.txt
clear neuron_predictor neuron_decompressor;
pred_enc = zeros(N, 1);
for n = 1:N, [~, pred_enc(n)] = neuron_predictor(x_stim(n), n == 1); end

e_dec = zeros(N, 1); k = 0; p = 1;
for cyc = 1:max(20000, numel(words)*128 + 64)
    [e_o, vld_o, rdy_o, ~] = golomb_rice_decoder_signed_top( ...
        words(min(p,end)), p <= numel(words), p == numel(words), cyc == 1);
    if p <= numel(words) && rdy_o, p = p + 1; end
    if vld_o && k < N, k = k + 1; e_dec(k) = double(e_o); end
    if k >= N && p > numel(words), break; end
end

% 2. Feed e_dec + pred_enc into neuron_decompressor and check lag/max_err
clear neuron_decompressor;
x_rec = zeros(N, 1);
for n = 1:N, [x_rec(n), ~] = neuron_decompressor(e_dec(n), pred_enc(n), n == 1); end
lag = find(x_rec ~= 0, 1, 'first') - 1; if isempty(lag), lag = 0; end
max_err = max(abs(x_rec(lag+1:end) - x_stim(1:end-lag)));
fprintf('decoded=%d/%d | lag=%d | max_err=%g\n', k, N, lag, max_err);
