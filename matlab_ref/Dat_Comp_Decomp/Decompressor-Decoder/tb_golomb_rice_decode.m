% tb_golomb_rice_decode.m
% End-to-end verification testbench for golomb_rice_decode.m.
% Reads compressed_stream.txt and compares decoded [q, r, u] against reference.

clear; clc;

stream_file = 'compressed_stream.txt';
qr_file     = 'qr_data.txt';
u_file      = 'unsigned_residuals.txt';

if ~isfile(stream_file) || ~isfile(qr_file) || ~isfile(u_file)
    error('Missing one or more required files: %s, %s, %s', stream_file, qr_file, u_file);
end

rx_words = uint32(load(stream_file));
qr_data  = load(qr_file);
ref_u    = uint16(load(u_file));

ref_q = uint8(qr_data(:, 1));
ref_r = uint8(qr_data(:, 2));
ref_k = uint8(qr_data(:, 3));

num_samples = length(ref_u);
num_words   = length(rx_words);

dec_q      = zeros(num_samples, 1, 'uint8');
dec_r      = zeros(num_samples, 1, 'uint8');
dec_u      = zeros(num_samples, 1, 'uint16');
dec_escape = false(num_samples, 1);

sym_idx = 0;

% Reset decoder before streaming
golomb_rice_decode(uint32(0), false, false, uint8(0), true);

for w = 1:num_words
    is_last_word = (w == num_words);

    % Feed incoming 32-bit word with current expected k
    k_curr = uint8(0);
    if sym_idx < num_samples
        k_curr = ref_k(sym_idx + 1);
    end

    [q_val, r_val, u_esc, is_esc, valid] = golomb_rice_decode( ...
        rx_words(w), true, is_last_word, k_curr, false);

    while valid
        sym_idx = sym_idx + 1;
        if sym_idx <= num_samples
            dec_q(sym_idx)      = q_val;
            dec_r(sym_idx)      = r_val;
            dec_escape(sym_idx) = is_esc;

            if is_esc
                dec_u(sym_idx) = u_esc;
            else
                k_used = ref_k(sym_idx);
                u_rec  = uint32(q_val) * bitshift(uint32(1), uint32(k_used)) + uint32(r_val);
                dec_u(sym_idx) = uint16(u_rec);
            end
        end

        % Drain any remaining complete symbols already buffered in shift_reg
        k_next = uint8(0);
        if sym_idx < num_samples
            k_next = ref_k(sym_idx + 1);
        end
        [q_val, r_val, u_esc, is_esc, valid] = golomb_rice_decode( ...
            uint32(0), false, false, k_next, false);
    end
end

% Compare decoded symbols and reconstructed unsigned residuals against reference
q_mismatches = sum(dec_q(1:min(sym_idx, num_samples)) ~= ref_q(1:min(sym_idx, num_samples)));
r_mismatches = sum(~dec_escape(1:min(sym_idx, num_samples)) & ...
    (dec_r(1:min(sym_idx, num_samples)) ~= ref_r(1:min(sym_idx, num_samples))));
u_mismatches = sum(dec_u(1:min(sym_idx, num_samples)) ~= ref_u(1:min(sym_idx, num_samples)));
count_diff   = abs(sym_idx - num_samples);

fprintf('=== Golomb-Rice Stream Decoder Verification ===\n');
fprintf('Words Read From Stream : %d words\n', num_words);
fprintf('Expected Symbols       : %d\n', num_samples);
fprintf('Decoded Symbols        : %d (count diff: %d)\n', sym_idx, count_diff);
fprintf('q Mismatches           : %d\n', q_mismatches);
fprintf('r Mismatches (normal)  : %d\n', r_mismatches);
fprintf('u Mismatches (total)   : %d\n', u_mismatches);

fprintf('rx_words(1) = 0x%08X (%s)\n', rx_words(1), dec2bin(rx_words(1), 32));
for n = 1:3
    fprintf('Sample %d: q=%u, r=%u, k=%u, u=%u\n', n, ref_q(n), ref_r(n), ref_k(n), ref_u(n));
end

if (count_diff == 0) && (q_mismatches == 0) && (r_mismatches == 0) && (u_mismatches == 0)
    fprintf('STATUS: PASS — Lossless 0-error symbol & residual recovery verified!\n');
else
    fprintf('STATUS: FAIL — Check bit packing / tail flush / k alignment.\n');
    first_bad = find((dec_u ~= ref_u) | (dec_q ~= ref_q), 1, 'first');
    if ~isempty(first_bad)
        fprintf('First mismatch at sample %d: dec_u=%u (q=%u, r=%u, esc=%d) vs ref_u=%u (q=%u, r=%u, k=%u)\n', ...
            first_bad, dec_u(first_bad), dec_q(first_bad), dec_r(first_bad), dec_escape(first_bad), ...
            ref_u(first_bad), ref_q(first_bad), ref_r(first_bad), ref_k(first_bad));
    end
end