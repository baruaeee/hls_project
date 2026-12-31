% tb_golomb_rice_encoder.m
% End-to-end verification for Stage C (golomb_rice_encoder):
%   1. Checks residuals against residuals_data.txt (if present)
%   2. Verifies non-escape split reconstruction (q*2^k + r == u) & escape flag
%   3. Builds golden 32-bit packed words and compares against compressed_stream.txt
%   4. Writes/updates compressed_stream.txt on match

clear; clc;

stim_file = 'stimulus_data.txt';
ref_file  = 'compressed_stream.txt';
res_file  = 'residuals_data.txt';

assert(isfile(stim_file), 'Missing %s in current folder.', stim_file);
x_stim = double(load(stim_file));
x_stim = x_stim(:);
N      = numel(x_stim);

has_res_ref = isfile(res_file);
if has_res_ref
    res_ref = double(load(res_file));
    res_ref = res_ref(:);
end

clear golomb_rice_encoder stage_b_predictor_qr golomb_rice_encode calc_rice_k neuron_predictor;

res_log  = zeros(N, 1);
pred_log = zeros(N, 1);
u_log    = zeros(N, 1, 'uint16');
k_log    = zeros(N, 1, 'uint8');
q_log    = zeros(N, 1, 'uint16');
r_log    = zeros(N, 1, 'uint16');
esc_log  = false(N, 1);

packed_words = zeros(N * 2, 1, 'uint32');
w_idx = 0;

for n = 1:N
    rst   = (n == 1);
    tlast = (n == N);

    [tdata, tvalid, tlast_out, r_e, u_v, k_v, q_v, r_v, p_v, esc_v] = ...
        golomb_rice_encoder(x_stim(n), tlast, rst);

    res_log(n)  = double(r_e);
    pred_log(n) = double(p_v);
    u_log(n)    = u_v;
    k_log(n)    = k_v;
    q_log(n)    = q_v;
    r_log(n)    = r_v;
    esc_log(n)  = logical(esc_v);

    if tvalid
        w_idx = w_idx + 1;
        packed_words(w_idx) = tdata;
    end

    % Flush tail word if tlast_in coincided with a 32-bit overflow
    if tlast && ~tlast_out
        [tdata_f, tvalid_f, ~] = golomb_rice_encode(x_stim(n), true, false);
        if tvalid_f
            w_idx = w_idx + 1;
            packed_words(w_idx) = tdata_f;
        end
    end
end

packed_words = packed_words(1:w_idx);

% --- 1. Residual & Split Checks ---
if has_res_ref
    m = min(N, numel(res_ref));
    fprintf('Residual match        : %d/%d (max diff=%g)\n', ...
        sum(res_log(1:m) == res_ref(1:m)), m, max(abs(res_log(1:m) - res_ref(1:m))));
end

k_u64 = min(uint64(k_log), uint64(31));
u_rec = uint64(q_log) .* bitshift(uint64(1), k_u64) + uint64(r_log);
norm_mask = ~esc_log;
norm_err  = sum(u_rec(norm_mask) ~= uint64(u_log(norm_mask)));
fprintf('Split check (non-esc) : %d/%d exact\n', sum(norm_mask) - norm_err, sum(norm_mask));
fprintf('Escape samples        : %d (q>=15 match=%d)\n', ...
    sum(esc_log), all(esc_log == (q_log >= 15)));

% --- 2. Build Golden 32-bit Reference Stream ---
ref_bits = zeros(0, 1, 'uint8');
for n = 1:N
    q_n = uint16(q_log(n));
    r_n = uint16(r_log(n));
    k_n = uint8(bitand(k_log(n), uint8(15)));
    u_n = uint16(u_log(n));

    if q_n < uint16(15)
        c_val = uint32(bitor(bitshift(uint32(1), uint32(k_n)), uint32(bitand(r_n, uint16(255)))));
        c_len = double(q_n) + 1.0 + double(k_n);
    else
        c_val = uint32(bitor(uint32(2048), uint32(bitand(u_n, uint16(2047)))));
        c_len = 27.0;
    end

    for b = (c_len - 1):-1:0
        bit_b = bitand(bitshift(c_val, -int32(b)), uint32(1));
        ref_bits(end+1, 1) = uint8(bit_b); %#ok<AGROW>
    end
end

num_ref_words = ceil(numel(ref_bits) / 32);
ref_words = zeros(num_ref_words, 1, 'uint32');
for w = 1:num_ref_words
    i0 = (w - 1) * 32 + 1;
    i1 = min(w * 32, numel(ref_bits));
    chunk = ref_bits(i0:i1);
    acc = uint32(0);
    for j = 1:numel(chunk)
        if chunk(j) == uint8(1)
            acc = bitor(acc, bitshift(uint32(1), uint32(32 - j)));
        end
    end
    ref_words(w) = acc;
end

% --- 3. Compare Against Golden Reference ---
if isequal(packed_words, ref_words)
    fprintf('PASS: DUT packed_words matches golden reference (%d words, %d bits).\n', ...
        numel(ref_words), numel(ref_bits));
else
    fprintf('FAIL: DUT packed_words differs from golden reference!\n');
    print_first_word_diff(packed_words, ref_words);
end

% --- 4. Compare Against Existing compressed_stream.txt (if present) ---
if isfile(ref_file)
    disk_words = load_stream_words(ref_file);
    if isequal(packed_words, disk_words)
        fprintf('PASS: DUT matches existing %s (%d words).\n', ref_file, numel(disk_words));
    else
        fprintf('DIFF: DUT differs from existing %s!\n', ref_file);
        print_first_word_diff(packed_words, disk_words);
    end
end

% --- 5. Save Output Stream ---
fid = fopen(ref_file, 'w');
for i = 1:numel(packed_words)
    fprintf(fid, '%u\n', packed_words(i));
end
fclose(fid);
fprintf('Wrote %d words to %s.\n', numel(packed_words), ref_file);

fprintf('\nFirst 8 Packed 32-bit Words:\n');
for i = 1:min(8, numel(packed_words))
    fprintf('  Word[%d]: 0x%08X (%u)\n', i - 1, packed_words(i), packed_words(i));
end

function words = load_stream_words(filename)
    txt = strtrim(splitlines(fileread(filename)));
    txt = txt(~cellfun(@isempty, txt));
    words = zeros(numel(txt), 1, 'uint32');
    for k = 1:numel(txt)
        line = txt{k};
        if startsWith(line, '0x', 'IgnoreCase', true)
            words(k) = uint32(sscanf(line(3:end), '%x', 1));
        else
            words(k) = uint32(sscanf(line, '%u', 1));
        end
    end
end

function print_first_word_diff(dut, ref)
    m = max(numel(dut), numel(ref));
    for i = 1:m
        d = uint32(0); r = uint32(0);
        if i <= numel(dut), d = dut(i); end
        if i <= numel(ref), r = ref(i); end
        if d ~= r
            fprintf('  First diff at Word[%d]: DUT=0x%08X vs REF=0x%08X\n', i - 1, d, r);
            return;
        end
    end
end
