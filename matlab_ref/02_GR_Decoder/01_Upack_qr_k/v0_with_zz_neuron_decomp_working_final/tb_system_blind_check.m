% tb_system_blind_check.m
% End-to-end check with golomb_rice_decoder_signed_top untouched + sticky saw_tlast + drain.

clear; clc;
words  = uint32(load('compressed_stream.txt')); words = words(:);
x_stim = double(load('stimulus_data.txt'));     x_stim = x_stim(:);
N = numel(x_stim);

clear golomb_rice_decoder_signed_top neuron_decompressor_blind;

e_dec      = zeros(N, 1);
x_rec      = zeros(N, 1);
e_cnt      = 0;
word_ptr   = 1;
saw_last   = false;
drain_cnt  = 0;
DRAIN_MAX  = 32;
MAX_CYCLES = max(20000, numel(words) * 128 + 128);

for cyc = 1:MAX_CYCLES
    rst    = (cyc == 1);
    in_vld = (word_ptr <= numel(words));
    tdata  = words(min(word_ptr, max(1, numel(words))));
    tlast  = in_vld && (word_ptr == numel(words));

    [e_o, vld_o, rdy_o, last_o] = golomb_rice_decoder_signed_top(tdata, in_vld, tlast, rst);

    if in_vld && rdy_o
        word_ptr = word_ptr + 1;
    end
    if last_o
        saw_last = true;
    end
    if saw_last && ~vld_o
        drain_cnt = drain_cnt + 1;
    end

    if vld_o && e_cnt < N
        e_cnt = e_cnt + 1;
        e_dec(e_cnt) = double(e_o);
        [x_k, ~] = neuron_decompressor_blind(e_dec(e_cnt), (e_cnt == 1));
        x_rec(e_cnt) = double(x_k);
    end

    if (e_cnt >= N && drain_cnt >= DRAIN_MAX) || (word_ptr > numel(words) && drain_cnt >= DRAIN_MAX)
        break;
    end
end

fprintf('decoded=%d/%d | saw_tlast=%d\n', e_cnt, N, saw_last);
