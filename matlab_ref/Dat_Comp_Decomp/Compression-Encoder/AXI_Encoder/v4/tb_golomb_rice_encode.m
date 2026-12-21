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

% --- Golden Bitstream Reference Check ---
ref_bits = [];
for n = 1:num_samples
    q_n = uint8(q_vals(n));
    r_n = uint8(r_vals(n));
    k_n = uint8(bitand(k_vals(n), uint8(15)));
    u_n = uint16(u_vals(n));

    if q_n < uint8(15)
        c_val = uint32(bitor(bitshift(uint32(1), uint32(k_n)), uint32(r_n)));
        c_len = double(q_n) + 1.0 + double(k_n);
    else
        c_val = uint32(bitor(uint32(2048), uint32(bitand(u_n, uint16(2047)))));
        c_len = 27.0;
    end

    % Extract exact c_len bits MSB-to-LSB from c_val
    for b = (c_len - 1):-1:0
        bit_b = bitand(bitshift(c_val, -int32(b)), uint32(1));
        ref_bits(end+1, 1) = uint8(bit_b); %#ok<AGROW>
    end
end

num_ref_words = ceil(length(ref_bits) / 32);
ref_words = zeros(num_ref_words, 1, 'uint32');
for w = 1:num_ref_words
    idx_start = (w - 1) * 32 + 1;
    idx_end   = min(w * 32, length(ref_bits));
    chunk     = ref_bits(idx_start:idx_end);
    word_acc  = uint32(0);
    for j = 1:length(chunk)
        if chunk(j) == uint8(1)
            shift_pos = uint32(32 - j);
            word_acc  = bitor(word_acc, bitshift(uint32(1), shift_pos));
        end
    end
    ref_words(w) = word_acc;
end

if isequal(compressed_words, ref_words)
    fprintf('PASS: compressed_words matches bit-exact golden reference (%d words, %d bits).\n', ...
        length(ref_words), length(ref_bits));
else
    fprintf('FAIL: Mismatch between compressed_words and golden reference!\n');
    max_len = max(length(compressed_words), length(ref_words));
    for i = 1:max_len
        cw = uint32(0); rw = uint32(0);
        if i <= length(compressed_words), cw = compressed_words(i); end
        if i <= length(ref_words),        rw = ref_words(i);        end
        if cw ~= rw
            fprintf('  First diff at Word[%d]: DUT=0x%08X (%u) vs REF=0x%08X (%u)\n', ...
                i-1, cw, cw, rw, rw);
            break;
        end
    end
end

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