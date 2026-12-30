function tb_golomb_rice_decoder_e()
% TB_GOLOMB_RICE_DECODER_E Verification of Golomb-Rice decoder + ZigZag unmap.
% Checks:
%   1. Isolated ZigZag inverse edge cases (including 11-bit max 2047).
%   2. Unsigned residuals (u_dec vs unsigned_residuals.txt).
%   3. Signed residuals (e_dec vs residuals_data.txt) at lag 0, plus lag scan
%      to diagnose sample-alignment shifts (e.g. startup/predictor padding).

    clear functions;

    % --- 1. Isolated ZigZag unit check ---
    u_edge = uint16([0, 1, 2, 3, 4, 5, 40, 145, 2047]);
    e_edge_exp = int16([0, -1, 1, -2, 2, -3, 20, -73, -1024]);
    e_edge_got = arrayfun(@(u) zigzag_inv_ref(u), u_edge);
    assert(isequal(e_edge_got, e_edge_exp), 'ZigZag reference sanity check failed');

    % --- 2. Load stimulus & references ---
    words = uint32(load('compressed_stream.txt')); words = words(:);
    e_ref = int16(load('residuals_data.txt'));    e_ref = e_ref(:);

    has_u_ref = exist('unsigned_residuals.txt', 'file') == 2;
    if has_u_ref
        u_ref = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);
    else
        u_ref = uint16([]);
        warning('unsigned_residuals.txt not found; skipping u_dec exact check.');
    end

    num_words   = numel(words);
    num_samples = numel(e_ref);

    u_dec = zeros(num_samples, 1, 'uint16');
    e_dec = zeros(num_samples, 1, 'int16');

    word_ptr   = 1;
    dec_idx    = 0;
    saw_last   = false;
    max_cycles = max(20000, num_samples * 40);

    % --- 3. Run DUT ---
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

        [u_o, e_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
            tdata, tvalid, tlast, rst);

        if tvalid && ready_o
            word_ptr = word_ptr + 1;
        end
        if vld_o
            dec_idx = dec_idx + 1;
            if dec_idx <= num_samples
                u_dec(dec_idx) = uint16(u_o);
                e_dec(dec_idx) = int16(e_o);
            end
        end
        if last_o
            saw_last = true;
        end

        if dec_idx >= num_samples && word_ptr > num_words
            break;
        end
    end

    n_cmp = min(dec_idx, num_samples);
    fprintf('Decoded %d / %d samples, consumed %d / %d words, saw_tlast=%d\n', ...
        n_cmp, num_samples, word_ptr - 1, num_words, saw_last);

    % --- 4. Verify ZigZag self-consistency on every decoded sample ---
    e_from_u = arrayfun(@(u) zigzag_inv_ref(u), u_dec(1:n_cmp));
    bad_zz = find(e_dec(1:n_cmp) ~= e_from_u);
    if ~isempty(bad_zz)
        fprintf('ZigZag self-check mismatch count: %d (first @ %d: e_dec=%d, from_u=%d)\n', ...
            numel(bad_zz), bad_zz(1), e_dec(bad_zz(1)), e_from_u(bad_zz(1)));
    end

    % --- 5. Verify u_dec against unsigned_residuals.txt ---
    u_ok = true;
    if has_u_ref
        n_u = min(n_cmp, numel(u_ref));
        bad_u = find(u_dec(1:n_u) ~= u_ref(1:n_u));
        if ~isempty(bad_u) || numel(u_ref) ~= num_samples
            u_ok = false;
            if ~isempty(bad_u)
                idx = bad_u(1);
                fprintf('u mismatch count=%d, first @ %d: dec=%u ref=%u\n', ...
                    numel(bad_u), idx, u_dec(idx), u_ref(idx));
            end
        end
    end

    % --- 6. Verify e_dec against residuals_data.txt (lag 0 + lag scan) ---
    bad_e = find(e_dec(1:n_cmp) ~= e_ref(1:n_cmp));
    e_ok  = isempty(bad_e) && (dec_idx == num_samples);
    if ~e_ok
        for i = 1:min(10, numel(bad_e))
            idx = bad_e(i);
            fprintf('e mismatch @ %d: dec=%d ref=%d (u_dec=%u)\n', ...
                idx, e_dec(idx), e_ref(idx), u_dec(idx));
        end

        % Scan lags d in [-16..16] where e_dec(i) is compared against e_ref(i + d)
        best_lag = 0;
        best_matches = -1;
        best_len = 0;
        for lag = -16:16
            if lag >= 0
                i_start = 1;
                r_start = 1 + lag;
            else
                i_start = 1 - lag;
                r_start = 1;
            end
            overlap = min(n_cmp - i_start + 1, num_samples - r_start + 1);
            if overlap <= 0, continue; end
            matches = sum(e_dec(i_start:i_start+overlap-1) == e_ref(r_start:r_start+overlap-1));
            if matches > best_matches
                best_matches = matches;
                best_lag = lag;
                best_len = overlap;
            end
        end
        fprintf('Alignment scan: best lag=%d (e_dec[i] vs e_ref[i%+d]) -> %d/%d exact\n', ...
            best_lag, best_lag, best_matches, best_len);
    end

    % --- 7. Final verdict ---
    if e_ok && u_ok && isempty(bad_zz)
        fprintf('PASS: exact match on %d samples\n', num_samples);
    else
        error('FAIL: e_mismatches=%d, u_ok=%d, zz_mismatches=%d, dec_idx=%d/%d', ...
            numel(bad_e), u_ok, numel(bad_zz), dec_idx, num_samples);
    end
end

function e = zigzag_inv_ref(u)
    u16 = bitand(uint16(u), uint16(2047));
    if bitand(u16, uint16(1)) == 0
        e = int16(bitshift(u16, -1));
    else
        e = -int16(bitshift(u16 + uint16(1), -1));
    end
end
