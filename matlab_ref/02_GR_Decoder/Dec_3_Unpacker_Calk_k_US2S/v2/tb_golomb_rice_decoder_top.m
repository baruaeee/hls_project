function tb_golomb_rice_decoder_top()
clear functions;

words  = uint32(load('compressed_stream.txt')); words = words(:);
u_ref  = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);

num_words   = numel(words);
num_samples = numel(u_ref);
u_dec       = zeros(num_samples, 1, 'uint16');
e_dec       = zeros(num_samples, 1, 'int16');

word_ptr = 1;
dec_idx  = 0;
e_idx    = 0;
saw_last = false;
max_cycles = 20000;

% e_rec lags u_valid by one cycle; track a one-cycle delayed valid
prev_vld = false;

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

    [e_o, u_o, vld_o, ready_o, last_o] = golomb_rice_decoder_top( ...
        tdata, tvalid, tlast, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end

    % u_rec is comb (same cycle as vld_o)
    if vld_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        u_dec(dec_idx) = uint16(u_o);
    end

    % e_rec is REGISTERED: sample it on the cycle AFTER vld_o fired
    if prev_vld && e_idx < num_samples
        e_idx = e_idx + 1;
        e_dec(e_idx) = int16(e_o);
    end
    prev_vld = vld_o;

    if last_o
        saw_last = true;
    end

    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

% Verify u (e is derived from u via ZigZag, so u exact => e exact)
if dec_idx ~= num_samples || ~isequal(u_dec, u_ref)
    bad = find(u_dec ~= u_ref, 1, 'first');
    if ~isempty(bad)
        fprintf('First u mismatch at %d: dec=%u ref=%u\n', ...
            bad, u_dec(bad), u_ref(bad));
    end
    error('Mismatch: decoded %d/%d samples', dec_idx, num_samples);
end

% Also verify e against ZigZag(u_ref) as a consistency check
e_ref = zeros(num_samples, 1, 'int16');
for i = 1:num_samples
    e_ref(i) = unsigned_to_signed_fixpt(u_ref(i));
end
if ~isequal(e_dec, e_ref)
    bad = find(e_dec ~= e_ref, 1, 'first');
    if ~isempty(bad)
        fprintf('First e mismatch at %d: dec=%d ref=%d\n', ...
            bad, e_dec(bad), e_ref(bad));
    end
    error('e mismatch');
end

fprintf('PASS: %d/%d exact (u & e), saw_tlast=%d\n', ...
    dec_idx, num_samples, saw_last);
end