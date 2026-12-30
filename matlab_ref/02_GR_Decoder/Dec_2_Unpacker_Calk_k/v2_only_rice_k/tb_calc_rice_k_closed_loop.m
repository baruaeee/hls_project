function tb_calc_rice_k_closed_loop()
% TB_CALC_RICE_K_CLOSED_LOOP Verifies calc_rice_k gating, reset behavior,
% and closed-loop blind Golomb-Rice decoding (no k sideband).

    clear functions; %#ok<CLFUNC> % Reset persistent state in DUTs

    % 1. Load reference unsigned residuals (fallback to synthetic bursty stream)
    if isfile('unsigned_residuals.txt')
        u_ref = double(load('unsigned_residuals.txt'));
    % elseif isfile('unsigned_residuals.txt')
        % u_ref = double(load('unsigned_residuals.txt'));
    else
        u_ref = [500, 320, 180, 90, 40, 20, 12, 8, 4, 2, 1, 0, 3, 2500, 15, 6];
    end
    u_ref = u_ref(:);
    N = numel(u_ref);

    % 2. Standalone gating & reset check for calc_rice_k
    k_init = calc_rice_k(0, false, true);
    assert(k_init == 2, 'Expected initial k=2 after reset, got %d', k_init);

    % Feed garbage values while u_valid=false; k must stay unchanged
    for i = 1:10
        k_stall = calc_rice_k(4095, false, false);
        assert(k_stall == 2, 'u_valid=false mutated k at iter %d', i);
    end

    % 3. Encoder pass (computes q, r, k causally and packs 32-bit AXI beats)
    calc_rice_k(0, false, true); % Reset encoder-side estimator
    enc_k_hist = zeros(N, 1);

    tdata_stream  = uint32([]);
    tlast_stream  = false(0, 1);
    % Q_MAX         = uint8(15);

    for n = 1:N
        u_curr = uint16(min(u_ref(n), 65535));
        k_curr = calc_rice_k(0, false, false); % Causal k for sample n
        enc_k_hist(n) = k_curr;

        k_shift = min(k_curr, uint8(8));
        q_val   = uint8(floor(double(u_curr) / (2^double(k_shift))));
        r_val   = uint8(mod(double(u_curr), 2^double(k_shift)));
        is_last = (n == N);

        [tdata, tvalid, tlast] = golomb_rice_encode( ...
            q_val, r_val, k_curr, u_curr, is_last, n == 1);

        if tvalid
            tdata_stream(end+1, 1) = tdata; %#ok<AGROW>
            tlast_stream(end+1, 1) = tlast; %#ok<AGROW>
        end

        % Update encoder-side window after encoding sample n
        calc_rice_k(u_curr, true, false);
    end

    % Drain any pending flush_pending beat
    max_drain = 4;
    for d = 1:max_drain
        [tdata, tvalid, tlast] = golomb_rice_encode( ...
            uint8(0), uint8(0), uint8(0), uint16(0), false, false);
        if tvalid
            tdata_stream(end+1, 1) = tdata; %#ok<AGROW>
            tlast_stream(end+1, 1) = tlast; %#ok<AGROW>
        else
            break;
        end
    end

    % 4. Closed-loop blind decoder pass (local calc_rice_k only)
    calc_rice_k(0, false, true); % Reset decoder-side estimator
    dec_u       = zeros(N, 1);
    dec_k_hist  = zeros(N, 1);
    dec_idx     = 0;

    beat_idx    = 1;
    num_beats   = numel(tdata_stream);
    max_cycles  = num_beats * 64 + 256;
    reset_dec   = true;
    saw_end     = false;

    for cyc = 1:max_cycles
        k_local = calc_rice_k(0, false, false);

        if beat_idx <= num_beats
            tdata_in  = tdata_stream(beat_idx);
            tvalid_in = true;
            tlast_in  = tlast_stream(beat_idx);
        else
            tdata_in  = uint32(0);
            tvalid_in = false;
            tlast_in  = false;
        end

        [u_rec, u_valid, tready_out, saw_tlast] = ...
            axi_golomb_rice_unpack_bitserial( ...
                tdata_in, tvalid_in, tlast_in, k_local, reset_dec);
        reset_dec = false;

        if tvalid_in && tready_out
            beat_idx = beat_idx + 1;
        end

        if u_valid
            dec_idx = dec_idx + 1;
            if dec_idx <= N
                dec_u(dec_idx)      = double(u_rec);
                dec_k_hist(dec_idx) = double(k_local);
            end
            % Feed decoded sample back into decoder's local estimator
            calc_rice_k(u_rec, true, false);
        end

        if (dec_idx >= N) && saw_tlast && (beat_idx > num_beats)
            saw_end = true;
            break;
        end

    end

    % 5. Assertions & summary
    fprintf('Packed AXI beats : %d\n', num_beats);
    fprintf('Decoded samples  : %d / %d\n', dec_idx, N);
    fprintf('Saw TLAST        : %d\n', saw_end);

    assert(dec_idx == N, 'Sample count mismatch: got %d, expected %d', dec_idx, N);

    % Note: escape mode (q >= 15) masks u to 11 bits (0..2047) in your encoder
    u_expected = double(bitand(uint16(min(u_ref, 65535)), uint16(2047)));
    u_expected(u_ref < 2048) = u_ref(u_ref < 2048);

    mismatches = find(dec_u ~= u_expected, 1);
    assert(isempty(mismatches), 'First residual mismatch at sample %d', mismatches);

    k_diff = max(abs(enc_k_hist - dec_k_hist));
    fprintf('Max |k_enc - k_dec|: %d\n', k_diff);
    assert(k_diff == 0, 'Encoder and decoder k trajectories diverged');

    fprintf('PASS: Closed-loop calc_rice_k + blind AXI unpacker matched.\n');
end
