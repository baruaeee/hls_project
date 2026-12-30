function diag = tb_golomb_rice_decoder_diag(push_to_base)
% TB_GOLOMB_RICE_DECODER_DIAG Diagnostic harness for golomb_rice_decoder_top.
% Prints per-sample decode trace, compares k trajectory vs reference,
% and exports results to base workspace so nothing is lost on error.

    if nargin < 1
        push_to_base = true;
    end

    clear functions; % Reset persistent state in decoder & calc_rice_k

    words = uint32(load('compressed_stream.txt')); words = words(:);
    u_ref = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);

    num_words   = numel(words);
    num_samples = numel(u_ref);

    % 1) Compute reference k trajectory from u_ref (causal, same as encoder)
    k_ref = zeros(num_samples, 1, 'uint8');
    for i = 1:num_samples
        k_ref(i) = calc_rice_k_ref_only(u_ref(i), i == 1);
    end

    % 2) Run decoder with cycle/word/sample logging
    u_dec        = zeros(num_samples, 1, 'uint16');
    dec_cycle    = zeros(num_samples, 1);
    dec_word_ptr = zeros(num_samples, 1);
    k_at_emit    = zeros(num_samples, 1, 'uint8');

    word_ptr = 1;
    dec_idx  = 0;
    saw_last = false;
    max_cycles = 20000;

    trace_rows = {};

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

        [u_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
            tdata, tvalid, tlast, rst);

        accepted = tvalid && ready_o;
        if accepted
            word_ptr = word_ptr + 1;
        end

        if vld_o
            dec_idx = dec_idx + 1;
            if dec_idx <= num_samples
                u_dec(dec_idx)        = uint16(u_o);
                dec_cycle(dec_idx)    = cyc;
                dec_word_ptr(dec_idx) = word_ptr - double(accepted);
                if dec_idx <= num_samples
                    k_at_emit(dec_idx) = k_ref(dec_idx);
                end

                ref_val = u_ref(dec_idx);
                match   = (u_dec(dec_idx) == ref_val);
                trace_rows(end+1, :) = { ...
                    dec_idx, cyc, word_ptr - double(accepted), ...
                    u_dec(dec_idx), ref_val, k_ref(dec_idx), match}; %#ok<AGROW>

                if dec_idx <= 12 || ~match
                    fprintf(['n=%3d | cyc=%5d | word=%3d | dec=%5u | ' ...
                             'ref=%5u | k_ref=%u | match=%d\n'], ...
                        dec_idx, cyc, word_ptr - double(accepted), ...
                        u_dec(dec_idx), ref_val, k_ref(dec_idx), match);
                end
            end
        end

        if last_o
            saw_last = true;
        end

        if dec_idx >= num_samples && word_ptr > num_words
            break;
        end
    end

    % 3) Package diagnostics
    diag = struct();
    diag.words        = words;
    diag.u_ref        = u_ref;
    diag.u_dec        = u_dec;
    diag.k_ref        = k_ref;
    diag.dec_cycle    = dec_cycle;
    diag.dec_word_ptr = dec_word_ptr;
    diag.num_words    = num_words;
    diag.words_consumed = word_ptr - 1;
    diag.dec_idx      = dec_idx;
    diag.saw_last     = saw_last;
    diag.trace        = trace_rows;

    if push_to_base
        assignin('base', 'diag', diag);
        assignin('base', 'u_dec', u_dec);
        assignin('base', 'u_ref', u_ref);
        assignin('base', 'k_ref', k_ref);
        assignin('base', 'words', words);
    end

    % 4) Summary check
    first_bad = find(u_dec ~= u_ref, 1, 'first');
    if isempty(first_bad) && dec_idx == num_samples
        fprintf('PASS: %d/%d exact, words_consumed=%d/%d, saw_tlast=%d\n', ...
            dec_idx, num_samples, word_ptr - 1, num_words, saw_last);
    else
        fprintf(['FAIL: decoded=%d/%d, words_consumed=%d/%d, ' ...
                 'saw_tlast=%d, first_mismatch=%d\n'], ...
            dec_idx, num_samples, word_ptr - 1, num_words, saw_last, first_bad);
        if ~isempty(first_bad)
            lo = max(1, first_bad - 2);
            hi = min(num_samples, first_bad + 3);
            fprintf('Window [%d..%d]:\n', lo, hi);
            for r = lo:hi
                fprintf('  n=%d: dec=%u, ref=%u, k_ref=%u, word=%d\n', ...
                    r, u_dec(r), u_ref(r), k_ref(r), dec_word_ptr(r));
            end
        end
    end
end

function k_out = calc_rice_k_ref_only(u_in, reset)
    persistent u_hist win_sum k_reg
    WIN_SIZE = uint16(8);
    K_MAX    = uint8(8);
    INIT_U   = uint16(4);

    if isempty(u_hist) || reset
        u_hist  = repmat(INIT_U, 1, 8);
        win_sum = uint32(INIT_U) * uint32(WIN_SIZE);
        k_reg   = uint8(2);
    end

    k_out = k_reg;
    avg_u = bitshift(win_sum, -3);

    if avg_u >= 256,     k_next = uint8(8);
    elseif avg_u >= 128, k_next = uint8(7);
    elseif avg_u >= 64,  k_next = uint8(6);
    elseif avg_u >= 32,  k_next = uint8(5);
    elseif avg_u >= 16,  k_next = uint8(4);
    elseif avg_u >= 8,   k_next = uint8(3);
    elseif avg_u >= 4,   k_next = uint8(2);
    elseif avg_u >= 2,   k_next = uint8(1);
    else,                k_next = uint8(0);
    end
    k_next = min(k_next, K_MAX);

    oldest  = u_hist(8);
    win_sum = win_sum + uint32(u_in) - uint32(oldest);
    u_hist(2:8) = u_hist(1:7);
    u_hist(1)   = uint16(u_in);
    k_reg       = k_next;
end
