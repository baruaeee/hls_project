clear; clc;
words  = uint32(load('compressed_stream.txt')); words = words(:);
u_ref  = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);
k_ref  = uint8(load('rice_k_values.txt')); k_ref = k_ref(:);

num_words   = numel(words);
num_samples = numel(u_ref);
u_dec       = zeros(num_samples, 1, 'uint16');

word_ptr = 1;
dec_idx  = 0;
saw_last = false;
max_cycles = 20000;   % generous for bit-serial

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
    [u_o, vld_o, ready_o, last_o] = axi_golomb_rice_unpack_bitserial( ...
        tdata, tvalid, tlast, k_curr, rst);
    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end
    if vld_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        u_dec(dec_idx) = uint16(u_o);
    end
    if last_o
        saw_last = true;
    end
    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

if dec_idx ~= num_samples || ~isequal(u_dec, u_ref)
    bad = find(u_dec ~= u_ref, 1, 'first');
    if ~isempty(bad)
        fprintf('First mismatch at sample %d: dec=%u ref=%u\n', ...
            bad, u_dec(bad), u_ref(bad));
    end
    error('Mismatch: decoded %d/%d samples', dec_idx, num_samples);
end
fprintf('PASS: %d/%d exact, saw_tlast=%d\n', dec_idx, num_samples, saw_last);