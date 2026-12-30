function diag_cov_k_mismatch()
% DIAG_COV_K_MISMATCH
% Self-contained diagnostic for the 21/22 coverage failure in
% tb_golomb_rice_from_compressed_stream without modifying
% golomb_rice_decoder_top.m.

    clear functions;

    u_cov = uint16([ ...
        0, 0, 0, 0, 0, 0, 0, 0, 0, ...   % drives k -> 0
        2047, ...                         % k=0 -> q=2047 >= 15 (escape!)
        2047, 2047, 2047, 2047, ...
        2047, 2047, 2047, 2047, ...       % drives k -> 8
        1500, 512, 15, 0 ]);

    [bits_cov, tr] = trace_encode_golomb_rice_stream(u_cov, 'reg1');
    words_cov = pack_bits_to_axi32(bits_cov);

    fprintf('=== [DIAG] Encoder Trace (idx 18..22) ===\n');
    fprintf('idx   u_ref   k_enc   avg_u   win_sum   bit_start  bit_end  n_bits\n');
    for i = 18:numel(u_cov)
        fprintf('%3d   %5d   %5d   %5d   %7d   %9d  %7d  %6d\n', ...
            i, tr.u_val(i), tr.k_used(i), tr.avg_u(i), tr.win_sum(i), ...
            tr.bit_start(i), tr.bit_end(i), tr.n_bits(i));
    end

    % --- Run decoder with per-strobe logging ---
    num_words  = numel(words_cov);
    num_samples = numel(u_cov);
    word_ptr   = 1;
    dec_idx    = 0;
    max_cycles = 20000;

    dec_cyc = zeros(num_samples, 1);
    dec_u   = zeros(num_samples, 1, 'uint16');
    dec_e   = zeros(num_samples, 1, 'int16');

    for cyc = 1:max_cycles
        rst = (cyc == 1);
        if word_ptr <= num_words
            tdata  = words_cov(word_ptr);
            tvalid = true;
            tlast  = (word_ptr == num_words);
        else
            tdata  = uint32(0);
            tvalid = false;
            tlast  = false;
        end

        [e_o, u_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
            tdata, tvalid, tlast, rst);

        if tvalid && ready_o
            word_ptr = word_ptr + 1;
        end

        if vld_o && dec_idx < num_samples
            dec_idx = dec_idx + 1;
            dec_cyc(dec_idx) = cyc;
            dec_u(dec_idx)   = uint16(u_o);
            dec_e(dec_idx)   = int16(e_o);
        end

        if dec_idx >= num_samples && word_ptr > num_words && last_o
            break;
        end
    end

    fprintf('\n=== [DIAG] Decoder Output vs Encoder Trace ===\n');
    fprintf('idx   u_ref   u_dec   match   k_enc   dec_cyc\n');
    n_show = max(dec_idx, num_samples);
    for i = 1:n_show
        if i <= dec_idx
            u_str = sprintf('%5d', dec_u(i));
            c_str = sprintf('%7d', dec_cyc(i));
            if i <= num_samples && dec_u(i) == u_cov(i)
                m_str = 'OK';
            else
                m_str = 'DIFF';
            end
        else
            u_str = '  ---';
            c_str = '    ---';
            m_str = 'MISS';
        end
        k_str = '  -';
        if i <= num_samples
            k_str = sprintf('%5d', tr.k_used(i));
        end
        fprintf('%3d   %5d   %s   %-4s   %s   %s\n', ...
            i, u_cov(i), u_str, m_str, k_str, c_str);
    end

    % --- Check what k value at bit 240 would decode 31 vs 15 ---
    b_from_240 = bits_cov(240:min(numel(bits_cov), 256));
    fprintf('\n[DIAG] bits_cov(240:end) = %s\n', num2str(b_from_240));
    for k_try = 0:8
        [val_try, next_bit, ok] = try_decode_rice_at(bits_cov, 240, k_try);
        if ok
            fprintf('  k_try=%d -> u=%4d, next_bit=%d\n', k_try, val_try, next_bit);
        else
            fprintf('  k_try=%d -> incomplete/escape\n', k_try);
        end
    end

    % --- Check if trailing flush bits allow a 22nd strobe ---
    bits_flush = [bits_cov, uint8(1), zeros(1, 31, 'uint8')];
    words_flush = pack_bits_to_axi32(bits_flush);
    [u_f, ~, idx_f, ~, ~, cyc_f] = run_stream_simple(words_flush, num_samples);
    fprintf('\n[DIAG] With trailing flush word: idx=%d/%d cyc=%d u_last=%d\n', ...
        idx_f, num_samples, cyc_f, u_f(max(1, idx_f)));
end

function [val, next_bit, ok] = try_decode_rice_at(bits, pos, k)
    ok = false;
    val = uint16(0);
    next_bit = pos;
    n = numel(bits);

    q = uint16(0);
    while pos <= n && bits(pos) == 0
        q = q + 1;
        pos = pos + 1;
    end
    if pos > n
        return;
    end
    pos = pos + 1; % consume terminating '1'

    if q >= 15
        if pos + 10 > n
            return;
        end
        esc_bits = bits(pos:pos+10);
        val = uint16(binvec_msb_to_uint32(esc_bits));
        next_bit = pos + 11;
        ok = true;
        return;
    end

    if k == 0
        val = q;
        next_bit = pos;
        ok = true;
        return;
    end

    if pos + k - 1 > n
        return;
    end
    rem_bits = bits(pos:pos+k-1);
    r = uint16(binvec_msb_to_uint32(rem_bits));
    val = bitor(bitshift(q, k), r);
    next_bit = pos + k;
    ok = true;
end

function v = binvec_msb_to_uint32(b)
    v = uint32(0);
    for i = 1:numel(b)
        v = bitor(bitshift(v, 1), uint32(b(i) ~= 0));
    end
end

function [u_dec, e_dec, dec_idx, words_consumed, saw_last, cyc] = ...
    run_stream_simple(words, num_samples)
    num_words = numel(words);
    u_dec = zeros(num_samples, 1, 'uint16');
    e_dec = zeros(num_samples, 1, 'int16');
    word_ptr = 1;
    dec_idx = 0;
    saw_last = false;
    max_cycles = 20000;

    for cyc = 1:max_cycles
        rst = (cyc == 1);
        if word_ptr <= num_words
            tdata = words(word_ptr);
            tvalid = true;
            tlast = (word_ptr == num_words);
        else
            tdata = uint32(0);
            tvalid = false;
            tlast = false;
        end

        [e_o, u_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
            tdata, tvalid, tlast, rst);

        if tvalid && ready_o
            word_ptr = word_ptr + 1;
        end
        if vld_o && dec_idx < num_samples
            dec_idx = dec_idx + 1;
            u_dec(dec_idx) = uint16(u_o);
            e_dec(dec_idx) = int16(e_o);
        end
        if last_o
            saw_last = true;
        end
        if dec_idx >= num_samples && word_ptr > num_words
            break;
        end
    end
    words_consumed = word_ptr - 1;
end

function [bits, tr] = trace_encode_golomb_rice_stream(u_vec, mode)
    n = numel(u_vec);
    u_hist  = uint16(4 * ones(1, 8));
    win_sum = uint32(32);
    k_reg   = uint8(2);
    bits    = uint8([]);

    tr.u_val     = zeros(n, 1, 'uint16');
    tr.k_used    = zeros(n, 1, 'uint8');
    tr.avg_u     = zeros(n, 1, 'uint32');
    tr.win_sum   = zeros(n, 1, 'uint32');
    tr.bit_start = zeros(n, 1, 'double');
    tr.bit_end   = zeros(n, 1, 'double');
    tr.n_bits    = zeros(n, 1, 'double');

    for i = 1:n
        avg_before = bitshift(win_sum, -3);
        if strcmp(mode, 'reg1')
            k = k_reg;
        else
            k = compute_k_no_break(avg_before);
        end

        u_val = bitand(uint16(u_vec(i)), uint16(2047));
        q = bitshift(u_val, -int32(k));

        if q >= uint16(15)
            unary = [zeros(1, 15, 'uint8'), uint8(1)];
            esc   = uint8(bitget(uint32(u_val), 11:-1:1));
            sym_bits = [unary, esc];
        else
            unary = [zeros(1, double(q), 'uint8'), uint8(1)];
            if k > uint8(0)
                r = bitand(u_val, uint16(bitshift(uint32(1), int32(k)) - 1));
                rem_bits = uint8(bitget(uint32(r), double(k):-1:1));
            else
                rem_bits = uint8([]);
            end
            sym_bits = [unary, rem_bits];
        end

        tr.u_val(i)     = u_val;
        tr.k_used(i)    = k;
        tr.avg_u(i)     = avg_before;
        tr.win_sum(i)   = win_sum;
        tr.bit_start(i) = numel(bits) + 1;
        bits            = [bits, sym_bits]; %#ok<AGROW>
        tr.bit_end(i)   = numel(bits);
        tr.n_bits(i)    = numel(sym_bits);

        oldest  = u_hist(8);
        u_hist  = [u_val, u_hist(1:7)];
        win_sum = win_sum - uint32(oldest) + uint32(u_val);

        if strcmp(mode, 'reg1')
            avg_after = bitshift(win_sum, -3);
            k_reg = compute_k_no_break(avg_after);
        end
    end
end

function k_out = compute_k_no_break(avg_u)
    u = uint32(avg_u);
    found = false;
    k_out = uint8(0);
    for b = 8:-1:0
        if ~found && (bitget(u, b + 1) ~= 0)
            k_out = uint8(b);
            found = true;
        end
    end
    if k_out > uint8(8)
        k_out = uint8(8);
    end
end

function words = pack_bits_to_axi32(bits)
    rem_bits = mod(numel(bits), 32);
    if rem_bits ~= 0
        bits = [bits, zeros(1, 32 - rem_bits, 'uint8')];
    end
    mat   = reshape(bits, 32, []).';
    pow2  = uint32(2 .^ (31:-1:0));
    words = sum(uint32(mat) .* pow2, 2, 'native');
end
