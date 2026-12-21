function tb_axi_golomb_rice_unpack_diag()
%#codegen
% Diagnostic testbench for axi_golomb_rice_unpack.
% Traces AXI handshakes, unpacked samples, and exact mismatches without stopping early.

    clc;
    fprintf('=== AXI Golomb-Rice Unpacker Diagnostic TB ===\n');

    % --- 1. Generate or load test stimulus & reference ---
    % If you already have a reference generator or MAT file, replace this block
    % with your exact reference bitstream and expected (u_ref, q_ref, r_ref, esc_ref).
    N_SAMPLES = 256;
    k_val     = uint8(3);
    [axi_words, axi_tlast, u_ref, q_ref, r_ref, esc_ref] = build_test_stream(N_SAMPLES, k_val);

    % Reset decoder
    [~, ~, ~, ~, ~, ~, ~] = axi_golomb_rice_unpack( ...
        uint32(0), false, false, k_val, true);

    % --- 2. Run cycle-accurate simulation ---
    max_cycles   = numel(axi_words) * 16 + 200;
    word_idx     = 1;
    num_words    = numel(axi_words);

    dec_u        = zeros(1, N_SAMPLES, 'double');
    dec_q        = zeros(1, N_SAMPLES, 'uint8');
    dec_r        = zeros(1, N_SAMPLES, 'uint8');
    dec_esc      = zeros(1, N_SAMPLES, 'logical');
    dec_sample_cyc = zeros(1, N_SAMPLES);
    unpacked_cnt = 0;
    words_sent   = 0;
    last_out_cyc = -1;

    % Keep small history of recent AXI words for root-cause tracing
    recent_words = zeros(1, 8, 'uint32');
    recent_cycs  = zeros(1, 8);
    hist_ptr     = 0;

    for cyc = 1:max_cycles
        % Drive AXI word if available and decoder was ready last cycle
        if word_idx <= num_words
            tvalid_in = true;
            tdata_in  = axi_words(word_idx);
            tlast_in  = axi_tlast(word_idx);
        else
            tvalid_in = false;
            tdata_in  = uint32(0);
            tlast_in  = false;
        end

        [q_out, r_out, u_esc_out, is_escape_out, valid_out, last_out, tready_out] = ...
            axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, k_val, false);

        if tvalid_in && tready_out
            words_sent = words_sent + 1;
            hist_ptr = mod(hist_ptr, 8) + 1;
            recent_words(hist_ptr) = tdata_in;
            recent_cycs(hist_ptr)  = cyc;
            word_idx = word_idx + 1;
        end

        if valid_out && (unpacked_cnt < N_SAMPLES)
            unpacked_cnt = unpacked_cnt + 1;
            if is_escape_out
                u_val = double(u_esc_out);
            else
                u_val = double(q_out) * (2^double(k_val)) + double(r_out);
            end
            dec_u(unpacked_cnt)          = u_val;
            dec_q(unpacked_cnt)          = q_out;
            dec_r(unpacked_cnt)          = r_out;
            dec_esc(unpacked_cnt)        = is_escape_out;
            dec_sample_cyc(unpacked_cnt) = cyc;
        end

        if last_out && (last_out_cyc < 0)
            last_out_cyc = cyc;
        end

        % Stop early once all words sent, all samples unpacked, and quiet for 10 cycles
        if (word_idx > num_words) && (unpacked_cnt >= N_SAMPLES) && (cyc > dec_sample_cyc(end) + 10)
            break;
        end
    end

    % --- 3. Summary & Mismatch Trace ---
    fprintf('AXI Words Consumed : %d / %d\n', words_sent, num_words);
    fprintf('Samples Unpacked   : %d / %d\n', unpacked_cnt, N_SAMPLES);
    fprintf('Escape Codewords   : %d\n', sum(dec_esc));
    fprintf('last_out Cycle     : %d\n', last_out_cyc);

    mismatch_count = 0;
    max_trace_show = 25;

    fprintf('\n--- Mismatch Trace (up to first %d) ---\n', max_trace_show);
    for i = 1:N_SAMPLES
        if i > unpacked_cnt
            mismatch_count = mismatch_count + 1;
            if mismatch_count <= max_trace_show
                fprintf(['[Sample %3d] MISSING OUTPUT | REF: u=%g (q=%d, r=%d, esc=%d) | ' ...
                         'DEC: <not unpacked> | Last AXI word=0x%08X at cyc %d\n'], ...
                         i, u_ref(i), q_ref(i), r_ref(i), esc_ref(i), ...
                         recent_words(max(1, hist_ptr)), recent_cycs(max(1, hist_ptr)));
            end
            continue;
        end

        u_ok   = (dec_u(i) == u_ref(i));
        q_ok   = (dec_q(i) == q_ref(i));
        r_ok   = (dec_r(i) == r_ref(i));
        esc_ok = (dec_esc(i) == esc_ref(i));

        if ~(u_ok && q_ok && r_ok && esc_ok)
            mismatch_count = mismatch_count + 1;
            if mismatch_count <= max_trace_show
                % Classify likely cause
                if ~esc_ok
                    diag_tag = 'ESC_MISMATCH';
                elseif ~q_ok && ~r_ok
                    diag_tag = 'BIT_SHIFT_OR_ENDIAN';
                elseif ~q_ok
                    diag_tag = 'UNARY_Q_MISMATCH';
                else
                    diag_tag = 'REM_R_MISMATCH';
                end

                fprintf(['[Sample %3d @ cyc %4d] %-19s | ' ...
                         'DEC: u=%-4g (q=%2d, r=%2d, esc=%d) | ' ...
                         'REF: u=%-4g (q=%2d, r=%2d, esc=%d)\n'], ...
                         i, dec_sample_cyc(i), diag_tag, ...
                         dec_u(i), dec_q(i), dec_r(i), dec_esc(i), ...
                         u_ref(i), q_ref(i), r_ref(i), esc_ref(i));
            end
        end
    end

    fprintf('\nTotal Mismatched Samples : %d / %d\n', mismatch_count, N_SAMPLES);
    if mismatch_count > 0
        fprintf(['Diagnosis guide:\n' ...
                 '  - MISSING OUTPUT / Sample 1 wrong right away: check how AXI 32-bit words pack bits ' ...
                 '(MSB-first vs LSB-first) and whether k_in matches the bitstream encoder.\n' ...
                 '  - UNARY_Q_MISMATCH: check unary prefix polarity (leading zeros vs leading ones).\n' ...
                 '  - REM_R_MISMATCH: check remainder bit order and k_in width.\n']);
    else
        fprintf('ALL %d SAMPLES MATCHED EXACTLY.\n', N_SAMPLES);
    end
end

function [axi_words, axi_tlast, u_ref, q_ref, r_ref, esc_ref] = build_test_stream(n_samples, k_u8)
% Builds a deterministic MSB-first Golomb-Rice test stream packed into uint32 AXI words.
% Replace or adapt this with your project's own stimulus generator if you have one.
    rng(42);
    u_ref   = zeros(1, n_samples);
    q_ref   = zeros(1, n_samples, 'uint8');
    r_ref   = zeros(1, n_samples, 'uint8');
    esc_ref = false(1, n_samples);

    % Pack bits MSB-first into a bitstream array of 0/1
    bits = zeros(1, n_samples * 32, 'uint8');
    bit_pos = 0;

    k_int = double(k_u8);
    M = 2^k_int;

    for i = 1:n_samples
        % Include occasional larger values to exercise higher q and escape path
        if mod(i, 50) == 0
            u = 250;
        elseif mod(i, 13) == 0
            u = 40;
        else
            u = double(randi([0, 23], 1, 1));
        end

        q = floor(u / M);
        r = u - q * M;

        if q >= 15
            % Escape: 15 zeros + '1' stop bit + 11-bit u
            esc_ref(i) = true;
            q_ref(i)   = uint8(15);
            r_ref(i)   = uint8(0);
            u_ref(i)   = min(u, 2047);

            bits(bit_pos + (1:15)) = 0;
            bits(bit_pos + 16)     = 1;
            u_bits = uint8(bitget(uint16(u_ref(i)), 11:-1:1));
            bits(bit_pos + (17:27)) = u_bits;
            bit_pos = bit_pos + 27;
        else
            esc_ref(i) = false;
            q_ref(i)   = uint8(q);
            r_ref(i)   = uint8(r);
            u_ref(i)   = u;

            % Unary code for q: q zeros followed by '1'
            if q > 0
                bits(bit_pos + (1:q)) = 0;
            end
            bits(bit_pos + q + 1) = 1;
            bit_pos = bit_pos + q + 1;

            % Remainder r in k_int bits (MSB first)
            if k_int > 0
                r_bits = uint8(bitget(uint8(r), k_int:-1:1));
                bits(bit_pos + (1:k_int)) = r_bits;
                bit_pos = bit_pos + k_int;
            end
        end
    end

    % Pad to 32-bit word boundary
    rem_bits = mod(bit_pos, 32);
    if rem_bits ~= 0
        pad = 32 - rem_bits;
        bits(bit_pos + (1:pad)) = 0;
        bit_pos = bit_pos + pad;
    end
    bits = bits(1:bit_pos);

    num_words = bit_pos / 32;
    axi_words = zeros(1, num_words, 'uint32');
    axi_tlast = false(1, num_words);
    axi_tlast(end) = true;

    for w = 1:num_words
        sl = bits((w - 1) * 32 + (1:32));
        val = uint32(0);
        for b = 1:32
            if sl(b) ~= 0
                val = bitor(val, bitshift(uint32(1), 32 - b));
            end
        end
        axi_words(w) = val;
    end
end