% TB_AXI_GOLOMB_RICE_UNPACK_MOD
% Verifies modular axi_golomb_rice_unpack.m against:
%   - compressed_stream.txt (57 x uint32 AXI-Stream words)
%   - unsigned_residuals.txt (256 reference u values)
%   - qr_data.txt (256 rows: [q, r, k])
%   - rice_k_values.txt (256 reference k values)

clear; clc;

stream_file = 'compressed_stream.txt';
u_file      = 'unsigned_residuals.txt';
qr_file     = 'qr_data.txt';
k_file      = 'rice_k_values.txt';

required_files = {stream_file, u_file, qr_file, k_file, ...
    'axi_golomb_rice_unpack.m', 'axi_bit_reservoir.m', ...
    'unary_lzc_scan.m', 'codeword_extractor.m', 'qr_to_unsigned.m'};
for i = 1:numel(required_files)
    if ~isfile(required_files{i})
        error('Missing required file in current folder: %s', required_files{i});
    end
end

words   = uint32(load(stream_file));
words   = words(:);
u_ref   = uint16(load(u_file));
u_ref   = u_ref(:);
qr_ref  = load(qr_file);
k_ref   = uint8(load(k_file));
k_ref   = k_ref(:);

q_ref   = uint8(qr_ref(:, 1));
r_ref   = uint8(qr_ref(:, 2));

num_words   = numel(words);
num_samples = numel(u_ref);

u_dec       = zeros(num_samples, 1, 'uint16');
q_dec       = zeros(num_samples, 1, 'uint8');
r_dec       = zeros(num_samples, 1, 'uint8');
esc_flags   = false(num_samples, 1);
dec_idx     = 0;
word_ptr    = 1;
saw_last_o  = false;

max_cycles = num_words * 16 + num_samples * 8 + 64;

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

    [u_rec_o, u_valid_o, tready_o, last_o] = ...
        axi_golomb_rice_unpack(tdata, tvalid, tlast, k_curr, rst);

    if tvalid && tready_o
        word_ptr = word_ptr + 1;
    end

    if u_valid_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        u_val   = uint16(u_rec_o);
        k_div   = 2^double(k_curr);

        u_dec(dec_idx)     = u_val;
        q_dec(dec_idx)     = uint8(floor(double(u_val) / k_div));
        r_dec(dec_idx)     = uint8(mod(double(u_val), k_div));
        esc_flags(dec_idx) = (q_ref(dec_idx) >= 15);
    end

    if last_o
        saw_last_o = true;
    end

    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

u_match = isequal(u_dec, u_ref);
q_match = isequal(q_dec, q_ref);
r_match = isequal(r_dec, r_ref);

fprintf('=== Modular AXI Golomb-Rice Unpacker Verification ===\n');
fprintf('AXI Words Consumed    : %d / %d\n', word_ptr - 1, num_words);
fprintf('Samples Unpacked      : %d / %d\n', dec_idx, num_samples);
fprintf('Unsigned (u) Exact    : %d\n', u_match);
fprintf('Quotient (q) Exact    : %d\n', q_match);
fprintf('Remainder (r) Exact   : %d\n', r_match);
fprintf('Escape Samples (q>=15): %d\n', sum(esc_flags));
fprintf('Saw TLAST Boundary    : %d\n', saw_last_o);

if ~(u_match && q_match && r_match && dec_idx == num_samples)
    first_bad = find((u_dec ~= u_ref) | (q_dec ~= q_ref) | (r_dec ~= r_ref), 1, 'first');
    if ~isempty(first_bad)
        fprintf('First mismatch at sample %d: DEC=(u=%d, q=%d, r=%d) vs REF=(u=%d, q=%d, r=%d)\n', ...
            first_bad, u_dec(first_bad), q_dec(first_bad), r_dec(first_bad), ...
            u_ref(first_bad), q_ref(first_bad), r_ref(first_bad));
    end
    error('Modular AXI unpacker verification failed.');
end

% Optional inverse ZigZag check if unsigned_to_signed.m is on the path
if exist('unsigned_to_signed', 'file') == 2
    e_rec = zeros(num_samples, 1);
    for n = 1:num_samples
        e_rec(n) = unsigned_to_signed(u_dec(n));
    end
    fprintf('Inverse ZigZag range  : [%g, %g]\n', min(e_rec), max(e_rec));
end

fprintf('PASS: All 256 unpacked samples match reference streams bit-for-bit.\n');
