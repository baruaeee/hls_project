% diag_encoder_stream_check.m
% Complete isolation check for golomb_rice_encoder vs. compressed_stream.txt
% and round-trip verification through golomb_rice_decoder_signed_top.

clear; clc;

x_stim    = double(load('stimulus_data.txt')); x_stim = x_stim(:);
words_ref = uint32(load('compressed_stream.txt')); words_ref = words_ref(:);
N_stim    = numel(x_stim);

has_res_ref = (exist('residuals_data.txt', 'file') == 2);
if has_res_ref
    res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
end

has_dec_top = (exist('golomb_rice_decoder_signed_top', 'file') == 2);

% Clear persistent state across all functions before starting
clear golomb_rice_encoder neuron_predictor calc_rice_k golomb_rice_encode ...
      golomb_rice_decoder_signed_top;

max_cycles = N_stim + 16;
tdata_log  = zeros(max_cycles, 1, 'uint32');
tlast_log  = false(max_cycles, 1);
res_log    = zeros(N_stim, 1);
enc_cnt    = 0;
tx_cnt     = 0;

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

    [tdata_o, tvalid_o, tlast_o, res_o, ~, ~, ~] = ...
        golomb_rice_encoder(x_in, tvalid, tlast, rst);

    if cyc >= 2 && enc_cnt < N_stim
        enc_cnt = enc_cnt + 1;
        res_log(enc_cnt) = double(res_o);
    end

    if tvalid_o
        tx_cnt = tx_cnt + 1;
        tdata_log(tx_cnt) = tdata_o;
        tlast_log(tx_cnt) = tlast_o;
    end

    if cyc > N_stim && ~tvalid_o
        break;
    end
end

tx_words = tdata_log(1:tx_cnt);
tx_last  = tlast_log(1:tx_cnt);

fprintf('=== Summary ===\n');
fprintf('Encoded samples : %d | Packed words : %d (ref=%d, saw_tlast=%d)\n', ...
    enc_cnt, tx_cnt, numel(words_ref), any(tx_last));

if has_res_ref
    m = min(numel(res_ref), enc_cnt);
    fprintf('Residual match  : %d/%d (max diff=%g)\n', ...
        sum(res_log(1:m) == res_ref(1:m)), m, max(abs(res_log(1:m) - res_ref(1:m))));
end

% 1. Exact word-by-word comparison + first mismatches
m_cmp = min(tx_cnt, numel(words_ref));
exact_matches = (tx_words(1:m_cmp) == words_ref(1:m_cmp));
fprintf('Exact match     : %d/%d\n', sum(exact_matches), m_cmp);

mismatch_idx = find(~exact_matches);
fprintf('\n=== First 8 Word Mismatches ===\n');
for ii = 1:min(8, numel(mismatch_idx))
    k = mismatch_idx(ii);
    a = tx_words(k);
    b = words_ref(k);
    xor_val = bitxor(a, b);
    fprintf('idx %2d : tx=0x%08X  ref=0x%08X  xor=0x%08X  popcnt=%2d\n', ...
        k, a, b, xor_val, popcount32(xor_val));
end

% 2. Endian / byte-swap check
tx_bswap = swapbytes(tx_words(1:m_cmp));
fprintf('\nByte-swap (swapbytes) match : %d/%d\n', sum(tx_bswap == words_ref(1:m_cmp)), m_cmp);

% 3. Bit-reversal check
tx_brev = arrayfun(@bitrev32, tx_words(1:m_cmp));
fprintf('Bit-reverse (32-bit) match    : %d/%d\n', sum(tx_brev == words_ref(1:m_cmp)), m_cmp);

% 4. Shift / phase offset scan (-4..+4 words)
fprintf('\n=== Word Shift Scan ===\n');
for sh = -4:4
    if sh >= 0
        len_s = min(tx_cnt - sh, numel(words_ref));
        if len_s <= 0, continue; end
        hits = sum(tx_words((1+sh):(len_s+sh)) == words_ref(1:len_s));
    else
        off = -sh;
        len_s = min(tx_cnt, numel(words_ref) - off);
        if len_s <= 0, continue; end
        hits = sum(tx_words(1:len_s) == words_ref((1+off):(len_s+off)));
    end
    fprintf('shift %+d : %d/%d\n', sh, hits, len_s);
end

% 5. Round-trip decoder check on tx_words
if has_dec_top && tx_cnt > 0
    clear golomb_rice_decoder_signed_top;
    word_ptr = 1;
    dec_res  = zeros(N_stim * 4, 1);
    dec_cnt  = 0;
    dec_last = false;
    max_dec_cyc = tx_cnt * 64 + 128;

    for cyc = 1:max_dec_cyc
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
    m_rt = min(numel(dec_res), enc_cnt);
    fprintf('\n=== Round-Trip Decoder Check (tx_words) ===\n');
    fprintf('Decoded samples : %d (saw_tlast=%d)\n', dec_cnt, dec_last);
    fprintf('Match vs res_log: %d/%d\n', sum(dec_res(1:m_rt) == res_log(1:m_rt)), m_rt);
    if has_res_ref
        m_ref = min(numel(dec_res), numel(res_ref));
        fprintf('Match vs res_ref: %d/%d\n', sum(dec_res(1:m_ref) == res_ref(1:m_ref)), m_ref);
    end
end

function c = popcount32(x)
    x = uint32(x);
    c = 0;
    for b = 0:31
        c = c + double(bitand(bitshift(x, -b), uint32(1)));
    end
end

function y = bitrev32(x)
    x = uint32(x);
    y = uint32(0);
    for b = 0:31
        bit = bitand(bitshift(x, -b), uint32(1));
        y = bitor(y, bitshift(bit, 31 - b));
    end
end
