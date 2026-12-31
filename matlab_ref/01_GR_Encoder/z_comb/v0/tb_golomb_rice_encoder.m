% tb_golomb_rice_encoder.m
% Verification testbench for golomb_rice_encoder + optional decoder round-trip.

clear; clc;

x_stim = double(load('stimulus_data.txt'));
x_stim = x_stim(:);
N_stim = numel(x_stim);

has_res_ref  = (exist('residuals_data.txt', 'file') == 2);
has_strm_ref = (exist('compressed_stream.txt', 'file') == 2);
has_dec_top  = (exist('golomb_rice_decoder_signed_top', 'file') == 2);

if has_res_ref
    res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
end
if has_strm_ref
    words_ref = uint32(load('compressed_stream.txt')); words_ref = words_ref(:);
end

clear golomb_rice_encoder neuron_predictor calc_rice_k golomb_rice_encode;

max_cycles = N_stim + 8; % Margin for 1-cycle boundary + tlast flush
tdata_log  = zeros(max_cycles, 1, 'uint32');
tvalid_log = false(max_cycles, 1);
tlast_log  = false(max_cycles, 1);
res_log    = zeros(N_stim, 1);
pred_log   = zeros(N_stim, 1);
u_log      = zeros(N_stim, 1, 'uint16');
k_log      = zeros(N_stim, 1, 'uint8');

enc_cnt = 0;
tx_cnt  = 0;

for cyc = 1:max_cycles
    rst = (cyc == 1);
    if cyc <= N_stim
        x_in   = x_stim(cyc);
        tvalid = true;
        tlast  = (cyc == N_stim);
    else
        x_in   = 0;
        tvalid = false;
        tlast  = false;
    end

    [tdata_o, tvalid_o, tlast_o, res_o, pred_o, u_o, k_o] = ...
        golomb_rice_encoder(x_in, tvalid, tlast, rst);

    if cyc >= 2 && enc_cnt < N_stim
        enc_cnt = enc_cnt + 1;
        res_log(enc_cnt)  = double(res_o);
        pred_log(enc_cnt) = double(pred_o);
        u_log(enc_cnt)    = u_o;
        k_log(enc_cnt)    = k_o;
    end

    if tvalid_o
        tx_cnt = tx_cnt + 1;
        tdata_log(tx_cnt)  = tdata_o;
        tvalid_log(tx_cnt) = tvalid_o;
        tlast_log(tx_cnt)  = tlast_o;
    end

    if cyc > N_stim && ~tvalid_o
        break;
    end
end

tx_words = tdata_log(1:tx_cnt);
saw_last = any(tlast_log(1:tx_cnt));
fprintf('Encoded samples : %d | Packed words : %d (saw_tlast=%d)\n', ...
    enc_cnt, tx_cnt, saw_last);

if has_res_ref
    m = min(numel(res_ref), enc_cnt);
    fprintf('Residual match  : %d/%d (max diff=%g)\n', ...
        sum(res_log(1:m) == res_ref(1:m)), m, max(abs(res_log(1:m) - res_ref(1:m))));
end

if has_strm_ref
    m = min(numel(words_ref), tx_cnt);
    fprintf('Stream match    : %d/%d (ref words=%d)\n', ...
        sum(tx_words(1:m) == words_ref(1:m)), m, numel(words_ref));
end

% Optional round-trip check through golomb_rice_decoder_signed_top
if has_dec_top && tx_cnt > 0
    clear golomb_rice_decoder_signed_top;
    word_ptr = 1;
    dec_res  = zeros(max_cycles * 4, 1);
    dec_cnt  = 0;
    dec_last = false;

    for cyc = 1:(tx_cnt * 64 + 64)
        rst = (cyc == 1);
        if word_ptr <= tx_cnt
            tdata  = tx_words(word_ptr);
            tvld   = true;
            tlast  = (word_ptr == tx_cnt);
        else
            tdata  = uint32(0);
            tvld   = false;
            tlast  = false;
        end

        [e_o, e_vld, rdy_o, last_o] = golomb_rice_decoder_signed_top(tdata, tvld, tlast, rst);
        if tvld && rdy_o
            word_ptr = word_ptr + 1;
        end
        if e_vld
            dec_cnt = dec_cnt + 1;
            dec_res(dec_cnt) = double(e_o);
        end
        if last_o
            dec_last = true;
        end
        if word_ptr > tx_cnt && ~e_vld && cyc > (tx_cnt + 32)
            break;
        end
    end
    dec_res = dec_res(1:dec_cnt);
    m = min(numel(dec_res), enc_cnt);
    fprintf('Round-trip dec  : %d samples (saw_tlast=%d) | match=%d/%d\n', ...
        dec_cnt, dec_last, sum(dec_res(1:m) == res_log(1:m)), m);
end
