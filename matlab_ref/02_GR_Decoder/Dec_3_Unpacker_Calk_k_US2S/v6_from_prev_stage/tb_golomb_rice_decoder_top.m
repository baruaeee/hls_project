function tb_golomb_rice_decoder_e()
clear functions;

words = uint32(load('compressed_stream.txt')); words = words(:);
e_ref = int16(load('residuals_data.txt'));    e_ref = e_ref(:);

has_u_ref = exist('unsigned_residuals.txt', 'file') == 2;
if has_u_ref
    u_ref = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);
end

num_words   = numel(words);
num_samples = numel(e_ref);

u_dec = zeros(num_samples, 1, 'uint16');
e_dec = zeros(num_samples, 1, 'int16');

word_ptr   = 1;
dec_idx    = 0;
saw_last   = false;
max_cycles = max(20000, num_samples * 40);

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

    [u_o, e_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
        tdata, tvalid, tlast, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end
    if vld_o
        dec_idx = dec_idx + 1;
        if dec_idx <= num_samples
            u_dec(dec_idx) = uint16(u_o);
            e_dec(dec_idx) = int16(e_o);
        end
    end
    if last_o
        saw_last = true;
    end

    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

fprintf('Decoded %d / %d samples, consumed %d / %d words, saw_tlast=%d\n', ...
    min(dec_idx, num_samples), num_samples, word_ptr - 1, num_words, saw_last);

bad_e = find(e_dec ~= e_ref);
if ~isempty(bad_e)
    for i = 1:min(5, numel(bad_e))
        idx = bad_e(i);
        fprintf('e mismatch @ %d: dec=%d ref=%d (u_dec=%u)\n', ...
            idx, e_dec(idx), e_ref(idx), u_dec(idx));
    end
end

if has_u_ref
    bad_u = find(u_dec ~= u_ref);
    if ~isempty(bad_u)
        idx = bad_u(1);
        fprintf('u mismatch @ %d: dec=%u ref=%u\n', idx, u_dec(idx), u_ref(idx));
    end
end

if isempty(bad_e) && (~has_u_ref || isempty(bad_u)) && dec_idx == num_samples
    fprintf('PASS: exact match on %d samples\n', num_samples);
else
    error('FAIL: e_mismatches=%d, dec_idx=%d/%d', numel(bad_e), dec_idx, num_samples);
end
end
