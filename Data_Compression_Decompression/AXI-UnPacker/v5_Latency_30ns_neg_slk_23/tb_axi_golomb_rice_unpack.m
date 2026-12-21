% TB_AXI_GOLOMB_RICE_UNPACK Verifies axi_golomb_rice_unpack.m against
% compressed_stream.txt, qr_data.txt, and unsigned_residuals.txt.

clear; clc;

stream_file = 'compressed_stream.txt';
qr_file     = 'qr_data.txt';
u_file      = 'unsigned_residuals.txt';

if ~isfile(stream_file) || ~isfile(qr_file) || ~isfile(u_file)
    error('Missing compressed_stream.txt, qr_data.txt, or unsigned_residuals.txt.');
end

words  = uint32(load(stream_file));
words  = words(:);
qr_ref = load(qr_file);
u_ref  = uint16(load(u_file));
u_ref  = u_ref(:);

q_ref = uint8(qr_ref(:, 1));
r_ref = uint8(qr_ref(:, 2));
k_ref = uint8(qr_ref(:, 3));

num_words   = numel(words);
num_samples = numel(u_ref);

u_dec   = zeros(num_samples, 1, 'uint16');
q_dec   = zeros(num_samples, 1, 'uint8');
r_dec   = zeros(num_samples, 1, 'uint8');
esc_dec = false(num_samples, 1);
dec_idx = 0;

word_ptr   = 1;
max_cycles = num_words * 16 + num_samples * 4 + 32;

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

    if dec_idx < num_samples
        k_curr = k_ref(dec_idx + 1);
    else
        k_curr = uint8(0);
    end

    [q_o, r_o, u_esc_o, is_esc_o, v_o, ~, tready_o] = ...
        axi_golomb_rice_unpack(tdata, tvalid, tlast, k_curr, rst);

    if tvalid && tready_o
        word_ptr = word_ptr + 1;
    end

    if v_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        esc_dec(dec_idx) = is_esc_o;

        if is_esc_o
            u_val = u_esc_o;
        else
            u_val = uint16(q_o) * bitshift(uint16(1), uint16(k_curr)) + uint16(r_o);
        end

        k_num = 2^double(k_curr);
        u_dec(dec_idx) = u_val;
        q_dec(dec_idx) = uint8(floor(double(u_val) / k_num));
        r_dec(dec_idx) = uint8(mod(double(u_val), k_num));
    end

    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

u_match = isequal(u_dec, u_ref);
q_match = isequal(q_dec, q_ref);
r_match = isequal(r_dec, r_ref);

fprintf('=== AXI Golomb-Rice Unpacker Verification ===\n');
fprintf('AXI Words Read        : %d\n', num_words);
fprintf('Samples Unpacked      : %d / %d\n', dec_idx, num_samples);
fprintf('Unsigned (u) Exact    : %d\n', u_match);
fprintf('Quotient (q) Exact    : %d\n', q_match);
fprintf('Remainder (r) Exact   : %d\n', r_match);
fprintf('Escape Codewords Used : %d\n', sum(esc_dec));

if ~(u_match && q_match && r_match && dec_idx == num_samples)
    first_bad = find((u_dec ~= u_ref) | (q_dec ~= q_ref) | (r_dec ~= r_ref), 1, 'first');
    if ~isempty(first_bad)
        fprintf('First mismatch at sample %d: DEC=(u=%d, q=%d, r=%d) vs REF=(u=%d, q=%d, r=%d)\n', ...
            first_bad, u_dec(first_bad), q_dec(first_bad), r_dec(first_bad), ...
            u_ref(first_bad), q_ref(first_bad), r_ref(first_bad));
    end
    error('AXI unpacker verification failed.');
end

fprintf('PASS: All unpacked samples match reference streams bit-for-bit.\n');