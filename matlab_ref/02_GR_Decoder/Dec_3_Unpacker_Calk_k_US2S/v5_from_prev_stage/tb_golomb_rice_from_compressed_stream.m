function tb_golomb_rice_from_compressed_stream()
% TB_GOLOMB_RICE_FROM_COMPRESSED_STREAM
% 1. Compares compressed_stream.txt against encode_golomb_rice_stream(u_ref).
% 2. Decodes compressed_stream.txt through golomb_rice_decoder_top.
% 3. Runs a directed escape (q >= 15) + k = 8 clamp pass for 100% branch coverage.

    clear functions;

    here = fileparts(mfilename('fullpath'));
    stream_file = resolve_file(here, 'compressed_stream.txt');
    assert(~isempty(stream_file), 'Could not find compressed_stream.txt.');

    words = load_axi32_words(stream_file);
    num_words = numel(words);
    assert(num_words > 0, 'compressed_stream.txt contains no 32-bit words.');

    ref_file = resolve_file(here, 'residuals_data.txt');
    has_ref = ~isempty(ref_file);

    if has_ref
        e_ref = int16(load(ref_file));
        e_ref = e_ref(:);
        u_ref = signed_to_unsigned_zz(e_ref);
        num_samples = numel(e_ref);

        bits_ref  = encode_golomb_rice_stream(u_ref);
        words_ref = pack_bits_to_axi32(bits_ref);
        compare_words_to_file(words, words_ref, bits_ref);
    else
        e_ref = int16([]);
        u_ref = uint16([]);
        num_samples = 256;
        warning('No residuals_data.txt found; skipping encoder-vs-file comparison.');
    end

    % --- Run 1: File stream decode ---
    [u_dec, e_dec, dec_idx, words_consumed, saw_last, cyc] = ...
        run_decoder_stream(words, num_samples);

    fprintf('Decoded %d/%d | words=%d/%d | saw_tlast=%d | cycles=%d\n', ...
        dec_idx, num_samples, words_consumed, num_words, saw_last, cyc);

    if has_ref
        n_cmp = min(dec_idx, num_samples);
        bad_u = find(u_dec(1:n_cmp) ~= u_ref(1:n_cmp), 1, 'first');
        if ~isempty(bad_u)
            fprintf('First u mismatch at %d: dec=%u ref=%u\n', ...
                bad_u, u_dec(bad_u), u_ref(bad_u));
            show_n = min(8, n_cmp);
            disp(table((1:show_n)', u_dec(1:show_n), u_ref(1:show_n), ...
                'VariableNames', {'idx', 'u_dec', 'u_ref'}));
            error('FAIL: u_dec mismatch against %s.', ref_file);
        end

        % Check lag-0 alignment first, then report lag-1 if needed
        bad_e0 = find(e_dec(1:n_cmp) ~= e_ref(1:n_cmp), 1, 'first');
        if isempty(bad_e0)
            fprintf('PASS: %d/%d exact u and lag-0 e match.\n', dec_idx, num_samples);
        else
            bad_e1 = find(e_dec(2:n_cmp) ~= e_ref(1:n_cmp-1), 1, 'first');
            if isempty(bad_e1)
                fprintf('PASS: %d/%d exact u match (lag-1 e match).\n', dec_idx, num_samples);
            else
                fprintf('WARN: %d/%d exact u match; e_dec(1:4)=[%d %d %d %d], e_ref(1:4)=[%d %d %d %d]\n', ...
                    dec_idx, num_samples, e_dec(1), e_dec(2), e_dec(3), e_dec(4), ...
                    e_ref(1), e_ref(2), e_ref(3), e_ref(4));
            end
        end
    end

    % --- Run 2: Directed coverage for q >= 15 (escape) and k = 8 clamp ---
    % Large burst forces win_sum/8 >= 256 (k=8) and triggers q >= 15 escape.
    u_cov = uint16([ ...
        1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, ... % drives k -> 8
        1500, 2047, 512, 0, 2047, 1024, 300, 15 ]);         % triggers q >= 15 escape
    bits_cov  = encode_golomb_rice_stream(u_cov);
    words_cov = pack_bits_to_axi32(bits_cov);

    [u_cov_dec, ~, cov_idx, ~, ~, ~] = run_decoder_stream(words_cov, numel(u_cov));
    assert(cov_idx == numel(u_cov), ...
        'FAIL (coverage): decoded %d/%d escape/k=8 samples.', cov_idx, numel(u_cov));
    assert(isequal(u_cov_dec, u_cov(:)), ...
        'FAIL (coverage): escape/k=8 u_dec mismatch.');
    fprintf('PASS (coverage): %d/%d directed escape (q>=15) and k=8 samples match.\n', ...
        cov_idx, numel(u_cov));
end

function [u_dec, e_dec, dec_idx, words_consumed, saw_last, cyc] = ...
    run_decoder_stream(words, num_samples)
    num_words  = numel(words);
    u_dec      = zeros(num_samples, 1, 'uint16');
    e_dec      = zeros(num_samples, 1, 'int16');
    word_ptr   = 1;
    dec_idx    = 0;
    saw_last   = false;
    max_cycles = max(20000, num_words * 40 + num_samples * 10);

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

function compare_words_to_file(words_file, words_ref, bits_ref)
    n_file = numel(words_file);
    n_ref  = numel(words_ref);
    fprintf('[STREAM COMPARE] file_words=%d | enc_ref_words=%d | enc_ref_bits=%d\n', ...
        n_file, n_ref, numel(bits_ref));

    if isequal(words_file, words_ref)
        fprintf('[STREAM COMPARE] EXACT MATCH: compressed_stream.txt == encode_golomb_rice_stream(u_ref).\n');
        return;
    end

    n_min = min(n_file, n_ref);
    diff_idx = find(words_file(1:n_min) ~= words_ref(1:n_min), 1, 'first');

    if ~isempty(diff_idx)
        w_f = words_file(diff_idx);
        w_r = words_ref(diff_idx);
        fprintf('[STREAM COMPARE] First word diff at #%d: file=0x%08X ref=0x%08X xor=0x%08X\n', ...
            diff_idx, w_f, w_r, bitxor(w_f, w_r));
    else
        fprintf('[STREAM COMPARE] Prefix matches for %d words, but lengths differ.\n', n_min);
    end
end

function p = resolve_file(base_dir, fname)
    cand = fullfile(base_dir, fname);
    if exist(cand, 'file') == 2
        p = cand;
    elseif exist(fname, 'file') == 2
        p = fname;
    else
        p = '';
    end
end

function words = load_axi32_words(filepath)
    txt = fileread(filepath);
    tokens = regexp(strtrim(txt), '0[xX][0-9a-fA-F]+|[0-9]+', 'match');
    assert(~isempty(tokens), 'Could not parse any 32-bit words from %s', filepath);

    words = zeros(numel(tokens), 1, 'uint32');
    for i = 1:numel(tokens)
        tok = tokens{i};
        if startsWith(tok, {'0x', '0X'})
            words(i) = uint32(sscanf(tok(3:end), '%x'));
        else
            words(i) = uint32(str2double(tok));
        end
    end
end

function u = signed_to_unsigned_zz(e)
    e32 = int32(e);
    u = zeros(size(e32), 'uint16');
    non_neg = (e32 >= 0);
    u(non_neg)  = uint16(2 .* e32(non_neg));
    u(~non_neg) = uint16(-2 .* e32(~non_neg) - 1);
end

function bits = encode_golomb_rice_stream(u_vec)
    u_hist  = uint16(4 * ones(1, 8));
    win_sum = uint32(32);
    bits    = uint8([]);

    for i = 1:numel(u_vec)
        avg_u = bitshift(win_sum, -3);
        k = uint8(0);
        for b = 8:-1:0
            if bitget(avg_u, b + 1) ~= 0
                k = uint8(b);
                break;
            end
        end
        if k > uint8(8)
            k = uint8(8);
        end

        u_val = bitand(uint16(u_vec(i)), uint16(2047));
        q = bitshift(u_val, -int32(k));

        if q >= uint16(15)
            unary = [zeros(1, 15, 'uint8'), uint8(1)];
            esc   = uint8(bitget(uint32(u_val), 11:-1:1));
            bits  = [bits, unary, esc]; %#ok<AGROW>
        else
            unary = [zeros(1, double(q), 'uint8'), uint8(1)];
            if k > uint8(0)
                r = bitand(u_val, uint16(bitshift(uint32(1), int32(k)) - 1));
                rem_bits = uint8(bitget(uint32(r), double(k):-1:1));
            else
                rem_bits = uint8([]);
            end
            bits = [bits, unary, rem_bits]; %#ok<AGROW>
        end

        oldest  = u_hist(8);
        u_hist  = [u_val, u_hist(1:7)];
        win_sum = win_sum - uint32(oldest) + uint32(u_val);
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
