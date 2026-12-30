% quick_check_decompressor_pipeline.m
% Isolates:
%   1) golomb_rice_decoder_signed_top on compressed_stream.txt vs residuals_data.txt
%   2) neuron_decompressor alone with candidate predicted_in sources (zero vs local_pred)
%      using stimulus_data.txt and residuals_data.txt.

clear; clc;

% --- 1. Load inputs ---
words   = uint32(load('compressed_stream.txt')); words = words(:);
res_ref = double(load('residuals_data.txt'));    res_ref = res_ref(:);
x_stim  = double(load('stimulus_data.txt'));     x_stim = x_stim(:);

N_res  = numel(res_ref);
N_stim = numel(x_stim);

% --- 2. Check decoder stage alone ---
max_cycles = max(20000, numel(words) * 128 + 64);
e_dec = zeros(N_res, 1);
e_cnt = 0;
word_ptr = 1;
saw_last = false;

for cyc = 1:max_cycles
    rst = (cyc == 1);
    if word_ptr <= numel(words)
        tdata  = words(word_ptr);
        tvalid = true;
        tlast  = (word_ptr == numel(words));
    else
        tdata  = uint32(0);
        tvalid = false;
        tlast  = false;
    end

    [e_o, vld_o, ready_o, last_o] = golomb_rice_decoder_signed_top( ...
        tdata, tvalid, tlast, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end
    if last_o
        saw_last = true;
    end
    if vld_o && e_cnt < N_res
        e_cnt = e_cnt + 1;
        e_dec(e_cnt) = double(e_o);
    end
    if e_cnt >= N_res && word_ptr > numel(words)
        break;
    end
end

dec_exact = (e_cnt == N_res) && isequal(e_dec, res_ref);
fprintf('[Stage 1: Decoder] exact=%d (%d/%d), saw_tlast=%d\n', ...
    dec_exact, e_cnt, N_res, saw_last);
if ~dec_exact
    bad = find(e_dec(1:min(e_cnt,N_res)) ~= res_ref(1:min(e_cnt,N_res)), 1, 'first');
    if ~isempty(bad)
        fprintf('  First residual diff at %d: dec=%g ref=%g\n', bad, e_dec(bad), res_ref(bad));
    end
end

% --- 3. Check neuron_decompressor with predicted_in = 0.0 ---
clear neuron_decompressor;
x_zero = zeros(N_res, 1);
for n = 1:N_res
    rst = (n == 1);
    [x_k, ~] = neuron_decompressor(e_dec(n), 0.0, rst);
    x_zero(n) = double(x_k);
end
[lag_z, err_z, len_z] = eval_lag_error(x_zero, x_stim);
fprintf('[Stage 2a: pred_in=0] lag=%d, cmp_len=%d, max_abs_err=%g\n', lag_z, len_z, err_z);

% --- 4. Check neuron_decompressor with 1-sample-delayed internal predicted_in ---
clear neuron_decompressor;
x_self = zeros(N_res, 1);
pred_d = 0.0;
for n = 1:N_res
    rst = (n == 1);
    if rst
        pred_d = 0.0;
    end
    [x_k, pred_next] = neuron_decompressor(e_dec(n), pred_d, rst);
    x_self(n) = double(x_k);
    pred_d    = double(pred_next);
end
[lag_s, err_s, len_s] = eval_lag_error(x_self, x_stim);
fprintf('[Stage 2b: self-fed pred] lag=%d, cmp_len=%d, max_abs_err=%g\n', lag_s, len_s, err_s);

% --- 5. Optional: check against encoder-side predictor if available ---
if exist('neuron_predictor', 'file') == 2
    clear neuron_predictor neuron_decompressor;
    x_enc_pred = zeros(N_stim, 1);
    for n = 1:N_stim
        rst = (n == 1);
        [res_p, pred_p] = neuron_predictor(x_stim(n), rst);
        [x_k, ~] = neuron_decompressor(res_p, pred_p, rst);
        x_enc_pred(n) = double(x_k);
    end
    [lag_e, err_e, len_e] = eval_lag_error(x_enc_pred, x_stim);
    fprintf('[Stage 2c: pred->decomp roundtrip] lag=%d, cmp_len=%d, max_abs_err=%g\n', ...
        lag_e, len_e, err_e);
end

function [lag, max_err, cmp_len] = eval_lag_error(x_rec, x_ref)
    first_nz = find(x_rec ~= 0, 1, 'first');
    if isempty(first_nz)
        first_nz = 1;
    end
    lag = first_nz - 1;
    cmp_len = min(numel(x_rec) - first_nz + 1, numel(x_ref) - lag);
    if cmp_len <= 0
        max_err = NaN;
        cmp_len = 0;
        return;
    end
    max_err = max(abs(x_rec(first_nz:(first_nz + cmp_len - 1)) - x_ref(1:cmp_len)));
end
