% tb_decompressor_system_top.m
% End-to-end verification of golomb_rice_decoder_signed_top + neuron_decompressor
% using compressed_stream.txt and stimulus_data.txt.

clear; clc;

words = uint32(load('compressed_stream.txt'));
words = words(:);
x_stim = double(load('stimulus_data.txt'));
x_stim = x_stim(:);

num_words = numel(words);
N_stim    = numel(x_stim);
max_cycles = max(20000, num_words * 128 + 64);

x_rec_log   = zeros(max_cycles, 1);
vld_log     = false(max_cycles, 1);
last_log    = false(max_cycles, 1);

word_ptr = 1;
out_cnt  = 0;
saw_last = false;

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

    [x_o, vld_o, ready_o, last_o] = decompressor_system_top( ...
        tdata, tvalid, tlast, rst);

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

    if word_ptr > num_words && ~vld_o && cyc > (num_words + 32)
        break;
    end
end

x_valid_samples = x_rec_log(vld_log);
fprintf('Decoded valid samples : %d (saw_tlast=%d)\n', numel(x_valid_samples), saw_last);

% Align against stimulus_data.txt using first non-zero sample (matches tb_neuron_decompressor)
first_nz = find(x_valid_samples ~= 0, 1, 'first');
if isempty(first_nz)
    first_nz = 1;
end
lag = first_nz - 1;
cmp_len = min(numel(x_valid_samples) - first_nz + 1, N_stim - lag);

if cmp_len > 0
    x_ref = x_stim(1:cmp_len);
    x_cmp = x_valid_samples(first_nz:(first_nz + cmp_len - 1));
    max_err = max(abs(x_cmp - x_ref));
    fprintf('Detected lag          : %d samples\n', lag);
    fprintf('Compared samples      : %d\n', cmp_len);
    fprintf('Max abs error         : %g\n', max_err);
else
    warning('Not enough aligned samples to compare against stimulus_data.txt.');
end

figure('Name', 'End-to-End Decompressor System Check');
plot(x_stim(1:min(N_stim, numel(x_valid_samples))), 'DisplayName', 'stimulus\_data');
hold on;
if cmp_len > 0
    plot(x_cmp, '--', 'DisplayName', 'x\_rec (aligned)');
end
grid on;
legend('Location', 'best');
xlabel('Sample');
ylabel('Amplitude');
title('decompressor\_system\_top Reconstruction');
