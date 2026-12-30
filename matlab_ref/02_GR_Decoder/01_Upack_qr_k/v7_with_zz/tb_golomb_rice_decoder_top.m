% function tb_golomb_rice_decoder_top()
% TB_GOLOMB_RICE_DECODER_TOP Functional verification of the top module.
% Compares decoded residuals against reference unsigned_residuals.txt,
% verifying that the internal k trajectory matches the reference k
% (implicitly, via exact sample equality).

clear functions;

words  = uint32(load('compressed_stream.txt')); words = words(:);
u_ref  = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);

num_words   = numel(words);
num_samples = numel(u_ref);
u_dec       = zeros(num_samples, 1, 'uint16');

word_ptr = 1;
dec_idx  = 0;
saw_last = false;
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

    [u_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
        tdata, tvalid, tlast, rst);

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

fprintf('PASS: %d/%d exact, saw_tlast=%d\n', ...
    dec_idx, num_samples, saw_last);
% end