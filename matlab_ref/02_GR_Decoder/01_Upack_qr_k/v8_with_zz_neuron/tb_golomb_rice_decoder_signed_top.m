function tb_golomb_rice_decoder_signed_top()
% Verifies golomb_rice_decoder_signed_top against residuals_data.txt.

clear functions;

words = uint32(load('compressed_stream.txt')); words = words(:);
e_ref = int16(load('residuals_data.txt'));      e_ref = e_ref(:);

num_words   = numel(words);
num_samples = numel(e_ref);
e_dec       = zeros(num_samples, 1, 'int16');

word_ptr   = 1;
dec_idx    = 0;
saw_last   = false;
max_cycles = 20000;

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

    [e_o, vld_o, ready_o, last_o] = golomb_rice_decoder_signed_top( ...
        tdata, tvalid, tlast, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end
    if vld_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        e_dec(dec_idx) = e_o;
    end
    if last_o
        saw_last = true;
    end

    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

if dec_idx ~= num_samples || ~isequal(e_dec, e_ref)
    bad = find(e_dec ~= e_ref, 1, 'first');
    if ~isempty(bad)
        fprintf('First mismatch at sample %d: dec=%d ref=%d\n', ...
            bad, e_dec(bad), e_ref(bad));
    end
    error('Mismatch: decoded %d/%d samples', dec_idx, num_samples);
end

fprintf('PASS: %d/%d exact against residuals_data.txt, saw_tlast=%d\n', ...
    dec_idx, num_samples, saw_last);
end
