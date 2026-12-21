% tb_golomb_rice_encode.m
% Testbench for golomb_rice_encode.m
% Packs variable-length Golomb-Rice codewords into 32-bit AXI-Stream words.

clear; clc;

% 1. Load [q, r, k] and u Stimulus Data
qr_file = 'qr_data.txt';
u_file  = 'unsigned_residuals.txt';

if ~isfile(qr_file) || ~isfile(u_file)
    error('Missing %s or %s in current folder.', qr_file, u_file);
end

qr_data = load(qr_file);
u_vals  = load(u_file);

q_vals = uint8(qr_data(:, 1));
r_vals = uint8(qr_data(:, 2));
k_vals = uint8(qr_data(:, 3));
u_vals = uint16(u_vals);
num_samples = length(u_vals);

% Preallocate stream capture buffer
compressed_words = zeros(num_samples, 1, 'uint32');
word_idx = 0;

% 2. Stream Samples Through Bitstream Encoder
for n = 1:num_samples
    rst   = (n == 1);
    tlast = (n == num_samples);

    [tdata, tvalid, tlast_out] = golomb_rice_encode(q_vals(n), r_vals(n), k_vals(n), u_vals(n), tlast, rst);

    if tvalid
        word_idx = word_idx + 1;
        compressed_words(word_idx) = tdata;
    end

    % Edge case: if buffer had >=32 bits AND remaining bits on tlast, flush extra word
    if tlast && ~tlast_out
        [tdata_flush, tvalid_flush, ~] = golomb_rice_encode(uint8(0), uint8(0), uint8(0), uint16(0), true, false);
        if tvalid_flush
            word_idx = word_idx + 1;
            compressed_words(word_idx) = tdata_flush;
        end
    end
end

compressed_words = compressed_words(1:word_idx);

% 3. Save 32-bit Compressed AXI-Stream Words for Step 7 (Decoder Verification)
out_filename = 'compressed_stream.txt';
fid = fopen(out_filename, 'w');
for i = 1:length(compressed_words)
    fprintf(fid, '%u\n', compressed_words(i));
end
fclose(fid);

% 4. Compression Ratio & Throughput Summary
raw_bits_12bit  = num_samples * 12; % Original 12-bit sensor samples
raw_bits_16bit  = num_samples * 16; % Standard 16-bit bus samples
compressed_bits = length(compressed_words) * 32;

fprintf('=== Golomb-Rice 32-bit Stream Encoder Verification ===\n');
fprintf('Input Samples Encoded         : %d samples\n', num_samples);
fprintf('Output 32-bit AXI Words       : %d words (%d total bits)\n', length(compressed_words), compressed_bits);
fprintf('Compression Ratio (vs 12-bit) : %.2fx (%.1f%% size reduction)\n', ...
    raw_bits_12bit / compressed_bits, (1 - compressed_bits / raw_bits_12bit) * 100);
fprintf('Compression Ratio (vs 16-bit) : %.2fx (%.1f%% size reduction)\n', ...
    raw_bits_16bit / compressed_bits, (1 - compressed_bits / raw_bits_16bit) * 100);
fprintf('Saved compressed stream to    : %s\n', out_filename);

% 5. Display First 8 Packed 32-bit Hex Words
fprintf('\nFirst 8 Packed 32-bit AXI-Stream Words (Hex):\n');
for i = 1:min(8, length(compressed_words))
    fprintf('  Word[%d]: 0x%08X\n', i-1, compressed_words(i));
end