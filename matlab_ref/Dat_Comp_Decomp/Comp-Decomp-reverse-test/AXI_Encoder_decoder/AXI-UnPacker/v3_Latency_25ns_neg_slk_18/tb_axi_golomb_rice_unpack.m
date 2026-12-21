% TB_AXI_GOLOMB_RICE_UNPACK
% Verifies axi_golomb_rice_unpack against compressed_stream.txt,
% unsigned_residuals.txt, qr_data.txt, and rice_k_values.txt.
clear; clc;

stream_file = 'compressed_stream.txt';
u_file      = 'unsigned_residuals.txt';
qr_file     = 'qr_data.txt';
k_file      = 'rice_k_values.txt';

assert(isfile(stream_file), 'Missing %s in current folder.', stream_file);
assert(isfile(u_file),      'Missing %s in current folder.', u_file);

raw_words = readlines(stream_file);
raw_words = strtrim(raw_words(strlength(strtrim(raw_words)) > 0));
words = zeros(numel(raw_words), 1, 'uint32');
for idx = 1:numel(raw_words)
    s = char(raw_words(idx));
    if startsWith(s, "0x", "IgnoreCase", true)
        words(idx) = uint32(sscanf(s(3:end), '%x', 1));
    else
        words(idx) = uint32(str2double(s));
    end
end

u_ref = uint16(load(u_file));
u_ref = u_ref(:);
num_samples = numel(u_ref);
num_words   = numel(words);

has_qr = isfile(qr_file);
if has_qr
    qr_ref = load(qr_file);
end

has_k = isfile(k_file);
if has_k
    k_ref = uint8(load(k_file));
    k_ref = k_ref(:);
    assert(numel(k_ref) >= num_samples, 'rice_k_values.txt has fewer rows than unsigned_residuals.txt.');
end

q_dec   = zeros(num_samples, 1, 'uint8');
r_dec   = zeros(num_samples, 1, 'uint8');
esc_dec = zeros(num_samples, 1, 'uint16');
is_esc  = false(num_samples, 1);
u_rec   = zeros(num_samples, 1, 'uint16');

dec_idx  = 0;
word_ptr = 1;

[q_o, r_o, u_esc_o, is_esc_o, v_o, lst_o, rdy_o] = axi_golomb_rice_unpack( ...
    uint32(0), false, false, uint8(0), true);
assert(~v_o && ~lst_o && rdy_o, 'Reset failed.');

max_cycles = num_words * 32 + num_samples * 8 + 64;
for cyc = 1:max_cycles
    if dec_idx < num_samples
        if has_k
            k_curr = k_ref(dec_idx + 1);
        elseif has_qr && size(qr_ref, 2) >= 3
            k_curr = uint8(qr_ref(dec_idx + 1, 3));
        else
            k_curr = uint8(0);
        end
    else
        k_curr = uint8(0);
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

    [q_o, r_o, u_esc_o, is_esc_o, v_o, lst_o, rdy_o] = axi_golomb_rice_unpack( ...
        tdata, tvalid, tlast, k_curr, false);

    if tvalid && rdy_o
        word_ptr = word_ptr + 1;
    end

    if v_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        q_dec(dec_idx)   = q_o;
        r_dec(dec_idx)   = r_o;
        esc_dec(dec_idx) = u_esc_o;
        is_esc(dec_idx)  = is_esc_o;

        if is_esc_o
            u_rec(dec_idx) = u_esc_o;
        else
            scale = uint16(bitshift(uint32(1), uint32(k_curr)));
            u_rec(dec_idx) = uint16(q_o) * scale + uint16(r_o);
        end
    end

    if dec_idx >= num_samples && lst_o
        break;
    end
end

u_match = isequal(u_rec, u_ref);

fprintf('=== AXI Golomb-Rice Unpacker Verification ===\n');
fprintf('AXI Words Consumed : %d / %d\n', word_ptr - 1, num_words);
fprintf('Samples Unpacked   : %d / %d\n', dec_idx, num_samples);
fprintf('Escape Codewords   : %d\n', sum(is_esc));
fprintf('u_rec Exact Match  : %d\n', u_match);

if has_qr
    q_exp = zeros(num_samples, 1, 'uint16');
    r_exp = zeros(num_samples, 1, 'uint16');
    q_dec_eff = uint16(q_dec);
    r_dec_eff = uint16(r_dec);
    for n = 1:num_samples
        if has_k
            kn = double(k_ref(n));
        elseif size(qr_ref, 2) >= 3
            kn = double(qr_ref(n, 3));
        else
            kn = 0;
        end
        denom = 2^kn;
        q_exp(n) = uint16(floor(double(u_ref(n)) / denom));
        r_exp(n) = uint16(mod(double(u_ref(n)), denom));
        if is_esc(n)
            q_dec_eff(n) = uint16(floor(double(esc_dec(n)) / denom));
            r_dec_eff(n) = uint16(mod(double(esc_dec(n)), denom));
        end
    end
    fprintf('Derived q Match    : %d\n', isequal(q_dec_eff, q_exp));
    fprintf('Derived r Match    : %d\n', isequal(r_dec_eff, r_exp));
end

if ~u_match || dec_idx ~= num_samples
    bad = find(u_rec ~= u_ref, 1, 'first');
    if ~isempty(bad)
        fprintf('First u mismatch at sample %d: DEC u=%d (q=%d, r=%d, esc=%d) vs REF u=%d\n', ...
            bad, u_rec(bad), q_dec(bad), r_dec(bad), is_esc(bad), u_ref(bad));
    end
    error('Verification failed.');
end

disp('PASS: All unpacked values match reference files.');