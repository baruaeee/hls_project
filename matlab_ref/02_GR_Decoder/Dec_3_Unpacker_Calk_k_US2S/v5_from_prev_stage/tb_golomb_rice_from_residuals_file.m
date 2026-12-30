%function tb_golomb_rice_from_residuals_file()
% TB_GOLOMB_RICE_FROM_RESIDUALS_FILE End-to-end MATLAB testbench using
% residuals_data.txt (256 signed residuals in attached dataset).

    clear functions;

    if exist('residuals_data.txt', 'file') == 2
        e_ref = int16(load('residuals_data.txt'));
    elseif exist('residuals_data_2.txt', 'file') == 2
        e_ref = int16(load('residuals_data_2.txt'));
    else
        error('Could not find residuals_data.txt or residuals_data_2.txt.');
    end
    e_ref = e_ref(:);
    num_samples = numel(e_ref);

    % 1. Signed -> Unsigned ZigZag reference (matches unsigned_to_signed_fixpt)
    u_ref = signed_to_unsigned_zz(e_ref);

    % 2. Encode u_ref -> bitstream matching decoder's estimator & escape rules
    bitstream = encode_golomb_rice_stream(u_ref);
    words     = pack_bits_to_axi32(bitstream);
    num_words = numel(words);

    % 3. Drive golomb_rice_decoder_top
    u_dec = zeros(num_samples, 1, 'uint16');
    e_dec = zeros(num_samples, 1, 'int16');

    word_ptr   = 1;
    dec_idx    = 0;
    saw_last   = false;
    max_cycles = max(20000, num_words * 40 + num_samples * 10);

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

        if vld_o && dec_idx < num_samples
            dec_idx = dec_idx + 1;
            u_dec(dec_idx) = uint16(u_o);
            e_dec(dec_idx) = int16(e_o);
        end
       
        if last_o
            saw_last = true;
        end

        if dec_idx >= num_samples && word_ptr > num_words
            break;
        end
    end

    % 4. Verify exact match on both u and e
    u_ok = (dec_idx == num_samples) && isequal(u_dec, u_ref);
    e_ok = (dec_idx == num_samples) && isequal(e_dec, e_ref);

    if ~u_ok || ~e_ok
        bad_e = find(e_dec ~= e_ref, 1, 'first');
        bad_u = find(u_dec ~= u_ref, 1, 'first');
        if ~isempty(bad_e)
            fprintf('First e mismatch at %d: dec=%d ref=%d (u_dec=%u u_ref=%u)\n', ...
                bad_e, e_dec(bad_e), e_ref(bad_e), u_dec(bad_e), u_ref(bad_e));
        elseif ~isempty(bad_u)
            fprintf('First u mismatch at %d: dec=%u ref=%u\n', ...
                bad_u, u_dec(bad_u), u_ref(bad_u));
        end
        error('FAIL: decoded %d/%d samples (word_ptr=%d/%d, saw_tlast=%d)', ...
            dec_idx, num_samples, word_ptr - 1, num_words, saw_last);
    end

    fprintf('PASS: %d/%d exact (e & u), words=%d, bits=%d, saw_tlast=%d\n', ...
        dec_idx, num_samples, num_words, numel(bitstream), saw_last);
%end

function u = signed_to_unsigned_zz(e)
    e32 = int32(e);
    u = zeros(size(e32), 'uint16');
    non_neg = (e32 >= 0);
    u(non_neg)  = uint16(2 .* e32(non_neg));
    u(~non_neg) = uint16(-2 .* e32(~non_neg) - 1);
end

function bits = encode_golomb_rice_stream(u_vec)
    % Mirrors the decoder's initial window, k estimation, q>=15 escape,
    % and MSB-first bit ordering.
    u_hist  = uint16(4 * ones(1, 8));
    win_sum = uint32(32);
    bits    = uint8([]);

    for i = 1:numel(u_vec)
        avg_u = bitshift(win_sum, -3);
        k = uint8(0);
        for b = 8:-1:0
            if bitget(avg_u, b + 1) ~= 0
                k = uint8(b);
                break;
            end
        end
        if k > uint8(8)
            k = uint8(8);
        end

        u_val = bitand(uint16(u_vec(i)), uint16(2047));
        q = bitshift(u_val, -int32(k));

        if q >= uint16(15)
            % 15 zeros + stop bit '1' + 11-bit escape payload (MSB-first)
            unary = [zeros(1, 15, 'uint8'), uint8(1)];
            esc   = uint8(bitget(uint32(u_val), 11:-1:1));
            bits  = [bits, unary, esc]; %#ok<AGROW>
        else
            % q zeros + stop bit '1' + k remainder bits (MSB-first)
            unary = [zeros(1, double(q), 'uint8'), uint8(1)];
            if k > uint8(0)
                r = bitand(u_val, uint16(bitshift(uint32(1), int32(k)) - 1));
                rem_bits = uint8(bitget(uint32(r), double(k):-1:1));
            else
                rem_bits = uint8([]);
            end
            bits = [bits, unary, rem_bits]; %#ok<AGROW>
        end

        oldest  = u_hist(8);
        u_hist  = [u_val, u_hist(1:7)];
        win_sum = win_sum - uint32(oldest) + uint32(u_val);
    end
end

function words = pack_bits_to_axi32(bits)
    rem_bits = mod(numel(bits), 32);
    if rem_bits ~= 0
        bits = [bits, zeros(1, 32 - rem_bits, 'uint8')];
    end
    mat   = reshape(bits, 32, []).';
    pow2  = uint32(2 .^ (31:-1:0));
    words = sum(uint32(mat) .* pow2, 2, 'native');
end
