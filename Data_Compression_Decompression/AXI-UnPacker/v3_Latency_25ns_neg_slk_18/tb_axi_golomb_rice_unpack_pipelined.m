% TB_AXI_GOLOMB_RICE_UNPACK_PIPELINED
% Verifies axi_golomb_rice_unpack_pipelined.m against compressed_stream.txt,
% qr_data.txt, and unsigned_residuals.txt with tready_out handshake and
% 1-cycle Stage A -> Stage B pipeline alignment.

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

dec_idx    = 0;
word_ptr   = 1;
k_pipe_q   = uint8(0); % 1-cycle register aligning k with Stage B output
max_cycles = num_words * 20 + num_samples * 6 + 64;

for cyc = 1:max_cycles
    rst = (cyc == 1);
    if rst
        k_pipe_q = uint8(0);
    end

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
        axi_golomb_rice_unpack_pipelined(tdata, tvalid, tlast, k_curr, rst);

    % Consume decoded output using k aligned with the 1-cycle Stage A -> Stage B step
    if v_o && (dec_idx < num_samples)
        dec_idx = dec_idx + 1;
        esc_dec(dec_idx) = logical(is_esc_o);

        k_use = k_pipe_q;
        if logical(is_esc_o)
            u_val = uint16(u_esc_o);
        else
            u_val = uint16(q_o) * bitshift(uint16(1), uint16(k_use)) + uint16(r_o);
        end

        k_num = 2^double(k_use);
        u_dec(dec_idx) = u_val;
        q_dec(dec_idx) = uint8(floor(double(u_val) / k_num));
        r_dec(dec_idx) = uint8(mod(double(u_val), k_num));
    end

    % Advance AXI word pointer only on valid + ready handshake
    if tvalid && logical(tready_o)
        word_ptr = word_ptr + 1;
    end

    % Latch k for next cycle's Stage B output
    k_pipe_q = k_curr;

    if (dec_idx >= num_samples) && (word_ptr > num_words)
        break;
    end
end

u_match = isequal(u_dec, u_ref);
q_match = isequal(q_dec, q_ref);
r_match = isequal(r_dec, r_ref);

fprintf('=== Pipelined AXI Golomb-Rice Unpacker Verification ===\n');
fprintf('AXI Words Consumed    : %d / %d\n', min(word_ptr - 1, num_words), num_words);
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
    error('Pipelined AXI unpacker verification failed.');
end

fprintf('PASS: All 256 unpacked samples match reference streams bit-for-bit.\n');