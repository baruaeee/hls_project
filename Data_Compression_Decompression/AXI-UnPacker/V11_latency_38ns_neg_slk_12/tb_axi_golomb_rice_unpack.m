clear; clc;
stream_file = 'compressed_stream.txt';
u_file      = 'unsigned_residuals.txt';
qr_file     = 'qr_data.txt';
k_file      = 'rice_k_values.txt';

words  = uint32(load(stream_file)); words = words(:);
u_ref  = uint16(load(u_file));      u_ref = u_ref(:);
qr_ref = load(qr_file);
k_ref  = uint8(load(k_file));       k_ref = k_ref(:);
q_ref  = uint8(qr_ref(:, 1));
r_ref  = uint8(qr_ref(:, 2));

num_words   = numel(words);
num_samples = numel(u_ref);

u_dec   = zeros(num_samples, 1, 'uint16');
q_dec   = zeros(num_samples, 1, 'uint8');
r_dec   = zeros(num_samples, 1, 'uint8');
esc_cnt = 0; dec_idx = 0; word_ptr = 1; saw_last = false;
vld_prev = false;   % <-- NEW: u_valid of previous cycle (decode stream runs
% one sample ahead of the output stream)

max_cycles = num_words * 32 + num_samples * 8 + 128;

for cyc = 1:max_cycles
    rst = (cyc == 1);
    if word_ptr <= num_words
        tdata = words(word_ptr); tvalid = true; tlast = (word_ptr == num_words);
    else
        tdata = uint32(0); tvalid = false; tlast = false;
    end
    if dec_idx < num_samples
        % <-- CHANGED: k for the sample being DECODED now (= dec_idx + vld_prev
        % in 0-based terms); the pipelined DUT decodes one sample ahead of
        % u_valid, so k must lead the output count by one when the pipe is full.
        k_curr = k_ref(min(dec_idx + double(vld_prev) + 1, num_samples));
    else
        k_curr = uint8(0);
    end
    [u_rec_o, u_valid_o, tready_o, last_o] = ...
        axi_golomb_rice_unpack_pipe(tdata, tvalid, tlast, k_curr, rst);
    if tvalid && tready_o
        word_ptr = word_ptr + 1;
    end
    if u_valid_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        u_val = uint16(u_rec_o);
        k_div = 2^double(k_ref(dec_idx));   % k of the OUTPUT sample (unchanged)
        u_dec(dec_idx) = u_val;
        q_dec(dec_idx) = uint8(floor(double(u_val) / k_div));
        r_dec(dec_idx) = uint8(mod(double(u_val), k_div));
        if q_dec(dec_idx) >= 15
            esc_cnt = esc_cnt + 1;
        end
    end
    vld_prev = logical(u_valid_o);   % <-- NEW
    if last_o
        saw_last = true;
    end
    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

u_match = isequal(u_dec, u_ref);
q_match = isequal(q_dec, q_ref);
r_match = isequal(r_dec, r_ref);

fprintf('=== AXI Golomb-Rice Unpacker PIPELINED Verification ===\n');
fprintf('AXI Words Consumed  : %d / %d\n', word_ptr - 1, num_words);
fprintf('Samples Unpacked    : %d / %d\n', dec_idx, num_samples);
fprintf('Unsigned (u) Exact  : %d\n', u_match);
fprintf('Quotient (q) Exact  : %d\n', q_match);
fprintf('Remainder (r) Exact : %d\n', r_match);
fprintf('Escape Samples      : %d\n', esc_cnt);
fprintf('Saw TLAST           : %d\n', saw_last);

if ~(u_match && q_match && r_match && dec_idx == num_samples)
    first_bad = find((u_dec ~= u_ref) | (q_dec ~= q_ref) | (r_dec ~= r_ref), 1, 'first');
    if ~isempty(first_bad)
        fprintf('First mismatch at sample %d: DEC=(u=%d,q=%d,r=%d) REF=(u=%d,q=%d,r=%d)\n', ...
            first_bad, u_dec(first_bad), q_dec(first_bad), r_dec(first_bad), ...
            u_ref(first_bad), q_ref(first_bad), r_ref(first_bad));
    end
    error('Verification failed.');
end
fprintf('PASS: All %d samples match reference bit-for-bit.\n', num_samples);