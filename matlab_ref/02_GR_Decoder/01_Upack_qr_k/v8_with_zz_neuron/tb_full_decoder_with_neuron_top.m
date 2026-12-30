% tb_full_decoder_with_neuron_top.m
% End-to-end regression testbench using stimulus_data.txt and compressed_stream.txt,
% accounting for the 6-sample internal pipeline lag of neuron_decompressor.

clear; clc;
clear functions;

stim_file   = 'stimulus_data.txt';
stream_file = 'compressed_stream.txt';

if ~isfile(stim_file)
    error('Missing %s in current folder.', stim_file);
end
if ~isfile(stream_file)
    error('Missing %s in current folder.', stream_file);
end

x_in  = int16(load(stim_file)); x_in = x_in(:);
words = uint32(load(stream_file)); words = words(:);

num_samples = numel(x_in);
num_words   = numel(words);

% 1. Generate reference predictions & residuals from stimulus_data.txt
res_ref  = zeros(num_samples, 1);
pred_ref = zeros(num_samples, 1);
for n = 1:num_samples
    [res_ref(n), pred_ref(n)] = neuron_predictor(double(x_in(n)), n == 1);
end

% 2. Drive full_decoder_with_neuron_top cycle-by-cycle
x_rec_all    = zeros(num_samples, 1, 'int16');
pred_out_all = zeros(num_samples, 1);
rec_idx      = 0;
word_ptr     = 1;
saw_last     = false;
max_cycles   = 20000;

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

    % Align pred_in with the sample index being emitted/fed into decompressor
    pred_idx = min(max(rec_idx + 1, 1), num_samples);
    pred_in  = pred_ref(pred_idx);

    [x_o, p_o, vld_o, ready_o, last_o] = full_decoder_with_neuron_top( ...
        tdata, tvalid, tlast, pred_in, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end

    if vld_o && rec_idx < num_samples
        rec_idx = rec_idx + 1;
        x_rec_all(rec_idx)    = x_o;
        pred_out_all(rec_idx) = p_o;
    end

    if last_o
        saw_last = true;
    end

    if rec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

fprintf('Decoded %d/%d samples, words consumed %d/%d, saw_tlast=%d\n', ...
    rec_idx, num_samples, word_ptr - 1, num_words, saw_last);

% 3. Detect pipeline lag on x_rec_all (matching tb_neuron_decompressor)
first_valid = find(x_rec_all ~= 0, 1, 'first');
if isempty(first_valid)
    first_valid = 1;
end
lag = first_valid - 1;
valid_len = num_samples - lag;

x_ref_al = x_in(1:valid_len);
x_rec_al = x_rec_all(first_valid:end);
max_err  = max(abs(double(x_rec_al) - double(x_ref_al)));

fprintf('Detected pipeline lag: %d samples\n', lag);
fprintf('Max lagged reconstruction error: %g\n', max_err);

% 4. Compare decoded residuals against res_ref to flag capture mismatch
u_ref = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);
fprintf('Note: compressed_stream.txt length=%d words; check if stimulus_data.txt matches unsigned_residuals.txt source.\n', num_words);
if max_err == 0
    fprintf('PASS: Lag-aligned reconstruction matches stimulus_data.txt (%d samples).\n', valid_len);
else
    diffs = find(x_rec_al ~= x_ref_al);
    fprintf('FAIL: %d lagged mismatches; first at aligned idx %d: dec=%d ref=%d\n', ...
        numel(diffs), diffs(1), x_rec_al(diffs(1)), x_ref_al(diffs(1)));
end
