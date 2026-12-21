% TB_AXI_GOLOMB_RICE_UNPACK Testbench for axi_golomb_rice_unpack.m

clear; clc;

qr_file = 'qr_data.txt';
u_file  = 'unsigned_residuals.txt';

if ~isfile(qr_file) || ~isfile(u_file)
    error('Missing %s or %s in current folder.', qr_file, u_file);
end

qr_data     = load(qr_file);
u_ref       = uint16(load(u_file));
q_ref       = uint8(qr_data(:, 1));
r_ref       = uint8(qr_data(:, 2));
k_ref       = uint8(qr_data(:, 3));
num_samples = numel(u_ref);

% 1. Generate 32-bit packed AXI-Stream words using golomb_rice_encode
enc_words = zeros(num_samples + 4, 1, 'uint32');
enc_cnt   = 0;

for n = 1:num_samples
    rst   = (n == 1);
    tlast = (n == num_samples);
    [tdata, tvalid, tlast_out] = golomb_rice_encode( ...
        q_ref(n), r_ref(n), k_ref(n), u_ref(n), tlast, rst);

    if tvalid
        enc_cnt = enc_cnt + 1;
        enc_words(enc_cnt) = tdata;
    end

    if tlast && ~tlast_out
        [tdata_f, tvalid_f, ~] = golomb_rice_encode( ...
            uint8(0), uint8(0), uint8(0), uint16(0), true, false);
        if tvalid_f
            enc_cnt = enc_cnt + 1;
            enc_words(enc_cnt) = tdata_f;
        end
    end
end
enc_words = enc_words(1:enc_cnt);

% 2. Stream through axi_golomb_rice_unpack
q_got   = zeros(num_samples, 1, 'uint8');
r_got   = zeros(num_samples, 1, 'uint8');
u_got   = zeros(num_samples, 1, 'uint16');
esc_got = false(num_samples, 1);

dec_idx    = 0;
word_ptr   = 1;
max_cycles = 20000;

for cyc = 1:max_cycles
    rst = (cyc == 1);

    if dec_idx >= num_samples
        break;
    end

    tvalid_in    = (word_ptr <= enc_cnt) && (mod(cyc, 7) ~= 0);
    tlast_in     = (word_ptr == enc_cnt) && tvalid_in;
    sym_ready_in = (mod(cyc, 9) ~= 0);

    if word_ptr <= enc_cnt
        tdata_in = enc_words(word_ptr);
    else
        tdata_in = uint32(0);
    end

    k_idx = min(dec_idx + 1, num_samples);
    k_in  = k_ref(k_idx);

    [q_o, r_o, ~, u_o, esc_o, sym_v, tready_o] = axi_golomb_rice_unpack( ...
        tdata_in, tvalid_in, tlast_in, k_in, sym_ready_in, num_samples, rst);

    if tready_o && tvalid_in
        word_ptr = word_ptr + 1;
    end

    % Accept symbol when valid and downstream is ready
    if sym_v && sym_ready_in && (dec_idx < num_samples)
        dec_idx = dec_idx + 1;
        q_got(dec_idx)   = q_o;
        r_got(dec_idx)   = r_o;
        u_got(dec_idx)   = u_o;
        esc_got(dec_idx) = esc_o;
    end
end

if dec_idx < num_samples
    fprintf('Stall debug: dec_idx=%d, word_ptr=%d/%d, tvalid_in=%d, tready_o=%d, sym_v=%d, sym_ready_in=%d\n', ...
        dec_idx, word_ptr, enc_cnt, tvalid_in, tready_o, sym_v, sym_ready_in);
    error('Unpacker timed out after %d cycles: decoded %d / %d samples.', ...
        max_cycles, dec_idx, num_samples);
end

if dec_idx < num_samples
    error('Unpacker timed out after %d cycles: decoded %d / %d samples.', ...
        max_cycles, dec_idx, num_samples);
end

% Reconstruct u
u_reconstructed = zeros(num_samples, 1, 'uint16');
for n = 1:num_samples
    if esc_got(n)
        u_reconstructed(n) = u_got(n);
    else
        q_clamped = min(q_got(n), uint8(15));
        u_reconstructed(n) = uint16( ...
            uint32(q_clamped) * bitshift(uint32(1), uint32(k_ref(n))) + uint32(r_got(n)) );
    end
end

normal_mask = ~esc_got;
q_mismatch  = sum(q_got ~= min(q_ref, uint8(15)));
r_mismatch  = sum(r_got(normal_mask) ~= r_ref(normal_mask));
u_mismatch  = sum(u_reconstructed ~= u_ref);

for idx = 1:3
    fprintf('n=%d: q=(got %d, ref %d) r=(got %d, ref %d) k=%d esc=%d u_rec=%d u_ref=%d\n', ...
        idx, q_got(idx), q_ref(idx), r_got(idx), r_ref(idx), k_ref(idx), esc_got(idx), u_reconstructed(idx), u_ref(idx));
end

bad = find((q_got ~= min(q_ref, uint8(15))) | ...
    (normal_mask & (r_got ~= r_ref)) | ...
    (u_reconstructed ~= u_ref), 1, 'first');
if ~isempty(bad)
    fprintf('First mismatch at n=%d: q_got=%d (ref=%d), r_got=%d (ref=%d), u_rec=%d (ref=%d), k_ref=%d, esc=%d\n', ...
        bad, q_got(bad), min(q_ref(bad), uint8(15)), r_got(bad), r_ref(bad), ...
        u_reconstructed(bad), u_ref(bad), k_ref(bad), esc_got(bad));
end



fprintf('=== AXI Golomb-Rice Unpacker Verification ===\n');
fprintf('Cycles Executed       : %d\n', cyc);
fprintf('32-bit Words Consumed : %d / %d\n', word_ptr - 1, enc_cnt);
fprintf('Samples Decoded       : %d / %d\n', dec_idx, num_samples);
fprintf('Quotient (q) Mismatches   : %d\n', q_mismatch);
fprintf('Remainder (r) Mismatches  : %d\n', r_mismatch);
fprintf('Unsigned (u) Mismatches   : %d\n', u_mismatch);

if q_mismatch == 0 && r_mismatch == 0 && u_mismatch == 0
    fprintf('PASS: Bit-exact unpack round-trip achieved!\n');
else
    error('FAIL: Mismatch detected during unpack verification.');
end
