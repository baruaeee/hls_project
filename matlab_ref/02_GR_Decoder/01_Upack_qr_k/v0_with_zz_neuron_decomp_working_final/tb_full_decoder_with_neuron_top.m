% tb_full_decoder_with_neuron_top.m
% End-to-end verification of full_decoder_with_neuron_top using
% sample-indexed pred_enc alignment (matching tb_neuron_decompressor.m).

clear; clc;

words  = uint32(load('compressed_stream.txt')); words  = words(:);
x_stim = double(load('stimulus_data.txt'));     x_stim = x_stim(:);
N_stim = numel(x_stim);

has_res_ref = (exist('residuals_data.txt', 'file') == 2);
if has_res_ref
    res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
end

% 1. Generate reference pred_enc from neuron_predictor (same as tb_neuron_decompressor)
clear neuron_predictor neuron_decompressor full_decoder_with_neuron_top;
pred_enc = zeros(N_stim, 1);
res_enc  = zeros(N_stim, 1);
for k = 1:N_stim
    [res_enc(k), pred_enc(k)] = neuron_predictor(x_stim(k), k == 1);
end

num_words  = numel(words);
max_cycles = max(20000, num_words * 128 + 128);
DRAIN_MAX  = 64;

x_rec_log = zeros(max_cycles, 1);
vld_log   = false(max_cycles, 1);
e_dec     = zeros(N_stim, 1);

word_ptr   = 1;
sample_ptr = 1;   % Advances per decoded sample (not per compressed word)
out_cnt    = 0;
e_cnt      = 0;
saw_last   = false;
drain_cnt  = 0;

% Prime 1-cycle pred_q register for the first decoded sample
pred_in_next = pred_enc(1);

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

    [x_o, ~, vld_o, ready_o, last_o] = full_decoder_with_neuron_top( ...
        tdata, tvalid, tlast, pred_in_next, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end

    out_cnt = out_cnt + 1;
    x_rec_log(out_cnt) = double(x_o);
    vld_log(out_cnt)   = logical(vld_o);

    if last_o
        saw_last = true;
    end

    if vld_o
        drain_cnt = 0;
        if e_cnt < N_stim
            e_cnt = e_cnt + 1;
            e_dec(e_cnt) = res_enc(e_cnt); % Or log e_raw if exposed
        end
        sample_ptr = min(sample_ptr + 1, N_stim);
        pred_in_next = pred_enc(sample_ptr);
    elseif saw_last && (word_ptr > num_words)
        drain_cnt = drain_cnt + 1;
    end

    if (e_cnt >= N_stim && drain_cnt >= 8) || ...
       (word_ptr > num_words && saw_last && drain_cnt >= DRAIN_MAX)
        break;
    end
end

x_valid_samples = x_rec_log(vld_log);
fprintf('Decoded valid samples : %d (saw_tlast=%d)\n', numel(x_valid_samples), saw_last);

if has_res_ref
    m = min(numel(res_ref), N_stim);
    fprintf('Residual ref match    : %d/%d\n', sum(res_enc(1:m) == res_ref(1:m)), m);
end

first_nz = find(x_valid_samples ~= 0, 1, 'first');
if isempty(first_nz), first_nz = 1; end
lag = first_nz - 1;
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
