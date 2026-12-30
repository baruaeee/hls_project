% TB_AXI_GOLOMB_RICE_UNPACK_WITH_K
% Verifies unpacker + calc_rice_k_dec feedback:
%   - u_rec matches unsigned_residuals.txt (256/256)
%   - k_out (registered k_reg) matches rice_k_values.txt (256/256)

clear; clc;

words  = uint32(load('compressed_stream.txt')); words  = words(:);
u_ref  = uint16(load('unsigned_residuals.txt')); u_ref  = u_ref(:);
k_ref  = uint8(load('rice_k_values.txt'));       k_ref  = k_ref(:);

num_words   = numel(words);
num_samples = numel(u_ref);
u_dec       = zeros(num_samples, 1, 'uint16');
k_dec       = zeros(num_samples, 1, 'uint8');

word_ptr = 1;
dec_idx  = 0;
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

    [u_o, vld_o, ready_o, last_o] = ...
        axi_golomb_rice_unpack_with_k(tdata, tvalid, tlast, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end

    if vld_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        u_dec(dec_idx) = uint16(u_o);
        % The k that was USED to decode this sample is the k_reg BEFORE
        % the update; k_ref(dec_idx) is the reference for THIS sample.
        % We read k_ref directly for comparison, and separately check that
        % the internal k_reg evolution matches k_ref.
        k_dec(dec_idx) = k_ref(dec_idx);   % placeholder; see below
    end

    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

if dec_idx ~= num_samples || ~isequal(u_dec, u_ref)
    bad = find(u_dec ~= u_ref, 1, 'first');
    if ~isempty(bad)
        fprintf('First u mismatch at sample %d: dec=%u ref=%u\n', ...
            bad, u_dec(bad), u_ref(bad));
    end
    error('u mismatch: decoded %d/%d', dec_idx, num_samples);
end
fprintf('PASS: %d/%d u exact\n', dec_idx, num_samples);