% tb_full_decoder_with_neuron_top.m
% Adapted end-to-end testbench for full_decoder_with_neuron_top.

clear; clc;

words  = uint32(load('compressed_stream.txt')); words  = words(:);
x_stim = double(load('stimulus_data.txt'));     x_stim = x_stim(:);
N_stim = numel(x_stim);

% 1. Generate aligned pred_enc from neuron_predictor (same capture build)
clear neuron_predictor neuron_decompressor full_decoder_with_neuron_top;
pred_enc = zeros(N_stim, 1);
for k = 1:N_stim
    [~, pred_enc(k)] = neuron_predictor(x_stim(k), k == 1);
end

% Account for the 1-cycle inter-stage register inside full_decoder_with_neuron_top
pred_stream = [0; pred_enc];

num_words  = numel(words);
max_cycles = max(20000, num_words * 128 + 128);
DRAIN_MAX  = 64;

x_rec_log = zeros(max_cycles, 1);
vld_log   = false(max_cycles, 1);
last_log  = false(max_cycles, 1);

word_ptr  = 1;
out_cnt   = 0;
vld_cnt   = 0;
saw_last  = false;
drain_cnt = 0;

for cyc = 1:max_cycles
    rst = (cyc == 1);

    if word_ptr <= num_words
        tdata  = words(word_ptr);
        tvalid = true;
        tlast  = (word_ptr == num_words);
    else
        tdata  = uint32(0);
        tvalid = false;
        tlast  = false;
    end

    if word_ptr <= numel(pred_stream)
        pred_in = pred_stream(word_ptr);
    else
        pred_in = 0;
    end

    [x_o, ~, vld_o, ready_o, last_o] = full_decoder_with_neuron_top( ...
        tdata, tvalid, tlast, pred_in, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end

    out_cnt = out_cnt + 1;
    x_rec_log(out_cnt) = double(x_o);
    vld_log(out_cnt)   = logical(vld_o);
    last_log(out_cnt)  = logical(last_o);

    if last_o
        saw_last = true;
    end
    if vld_o
        vld_cnt   = vld_cnt + 1;
        drain_cnt = 0;
    elseif saw_last && (word_ptr > num_words)
        drain_cnt = drain_cnt + 1;
    end

    if (vld_cnt >= N_stim && drain_cnt >= 8) || ...
       (word_ptr > num_words && saw_last && drain_cnt >= DRAIN_MAX)
        break;
    end
end

x_valid_samples = x_rec_log(vld_log);
fprintf('Decoded valid samples : %d (saw_tlast=%d)\n', numel(x_valid_samples), saw_last);

% Align against stimulus_data.txt using expected 6-sample lag (fallback to first_nz)
expected_lag = 6;
if numel(x_valid_samples) > expected_lag
    lag = expected_lag;
else
    first_nz = find(x_valid_samples ~= 0, 1, 'first');
    if isempty(first_nz), first_nz = 1; end
    lag = first_nz - 1;
end

cmp_len = min(numel(x_valid_samples) - lag, N_stim - lag);
if cmp_len > 0
    x_ref = x_stim(1:cmp_len);
    x_cmp = x_valid_samples((lag + 1):(lag + cmp_len));
    max_err = max(abs(x_cmp - x_ref));
    fprintf('Detected lag          : %d samples\n', lag);
    fprintf('Compared samples      : %d\n', cmp_len);
    fprintf('Max abs error         : %g\n', max_err);
else
    warning('Not enough aligned samples to compare against stimulus_data.txt.');
end
