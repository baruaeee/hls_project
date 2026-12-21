function [x_rec, predicted] = neuron_decompressor(residual_in, predicted_in, reset)
% NEURON_DECOMPRESSOR Pipelined LMS predictive coding decompressor (II = 1).
% Reconstructs x_rec = predicted_in + residual_in and updates internal LMS
% weights and bias identically to neuron_predictor.m.

    NUM_TAPS  = 4;
    SCALE_UP  = 4096;    % 2^12
    INV_SCALE = 1/4096;  % 2^-12 (synthesizes to >> 12 wire slice)
    MU_STEP   = 1/4096;  % 2^-12 (synthesizes to >> 12 wire slice)
    W_MAX     = 16384;   % Clamp weights in Q12 (+/- 4.0)
    B_MAX     = 32768;   % Clamp bias

    persistent x_hist w b;
    persistent b_next_reg b_next_valid;
    persistent w_upd_reg b_upd_reg x_for_mac_0 x_for_mac_1 x_for_mac_2 x_for_mac_3 x_rec_for_mac mac_src_valid;
    persistent p1_reg p2_reg p3_reg p4_reg b_for_prod_reg x_for_prod_reg res_for_prod_reg grad_x_prod_0 grad_x_prod_1 grad_x_prod_2 grad_x_prod_3 prod_valid;
    persistent sum01_reg sum23_reg b_for_sum_reg x_for_sum_reg res_for_sum_reg grad_x_sum_0 grad_x_sum_1 grad_x_sum_2 grad_x_sum_3 sum_valid;
    persistent res_reg grad_x_res_0 grad_x_res_1 grad_x_res_2 grad_x_res_3 res_valid;
    persistent w_delta_reg b_delta_reg delta_valid;

    res_val  = double(residual_in);
    pred_val = double(predicted_in);
    x_curr   = pred_val + res_val;

    if isempty(x_hist) || reset
        x_hist           = zeros(NUM_TAPS, 1);
        w                = zeros(NUM_TAPS, 1);
        w(1)             = SCALE_UP; % 1.0 in Q12
        b                = 0;

        b_next_reg       = 0;
        b_next_valid     = false;

        w_upd_reg        = zeros(NUM_TAPS, 1);
        w_upd_reg(1)     = SCALE_UP; % 1.0 in Q12
        b_upd_reg        = 0;
        x_for_mac_0      = 0;
        x_for_mac_1      = 0;
        x_for_mac_2      = 0;
        x_for_mac_3      = 0;
        x_rec_for_mac    = 0;
        mac_src_valid    = false;

        p1_reg           = 0;
        p2_reg           = 0;
        p3_reg           = 0;
        p4_reg           = 0;
        b_for_prod_reg   = 0;
        x_for_prod_reg   = 0;
        res_for_prod_reg = 0;
        grad_x_prod_0    = 0;
        grad_x_prod_1    = 0;
        grad_x_prod_2    = 0;
        grad_x_prod_3    = 0;
        prod_valid       = false;

        sum01_reg        = 0;
        sum23_reg        = 0;
        b_for_sum_reg    = 0;
        x_for_sum_reg    = 0;
        res_for_sum_reg  = 0;
        grad_x_sum_0     = 0;
        grad_x_sum_1     = 0;
        grad_x_sum_2     = 0;
        grad_x_sum_3     = 0;
        sum_valid        = false;

        res_reg          = 0;
        grad_x_res_0     = 0;
        grad_x_res_1     = 0;
        grad_x_res_2     = 0;
        grad_x_res_3     = 0;
        res_valid        = false;

        w_delta_reg      = zeros(NUM_TAPS, 1);
        b_delta_reg      = 0;
        delta_valid      = false;
    end

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    predicted = 0;
    x_rec     = 0;

    % --- Stage 0: Commit pre-clamped b_next_reg ---
    if b_next_valid
        b = b_next_reg;
    end

    % --- Stage 1: Compute clamped b_next_reg & commit weights w ---
    if delta_valid
        b_next_reg   = max(min(b + b_delta_reg, B_MAX), -B_MAX);
        b_next_valid = true;
        for i = 1:NUM_TAPS
            w(i) = max(min(w(i) + w_delta_reg(i), W_MAX), -W_MAX);
        end
    else
        b_next_reg   = 0;
        b_next_valid = false;
    end

    % --- Stage 2: Compute LMS gradient deltas from registered res_reg ---
    if res_valid
        b_delta_reg    = floor((res_reg * SCALE_UP) * MU_STEP);
        w_delta_reg(1) = floor((res_reg * grad_x_res_0) * MU_STEP);
        w_delta_reg(2) = floor((res_reg * grad_x_res_1) * MU_STEP);
        w_delta_reg(3) = floor((res_reg * grad_x_res_2) * MU_STEP);
        w_delta_reg(4) = floor((res_reg * grad_x_res_3) * MU_STEP);
        delta_valid    = true;
    else
        b_delta_reg    = 0;
        w_delta_reg    = zeros(NUM_TAPS, 1);
        delta_valid    = false;
    end

    % --- Stage 3: Compute local prediction & latch residual for adaptation ---
    if sum_valid
        acc          = b_for_sum_reg + (sum01_reg + sum23_reg);
        predicted    = floor(acc * INV_SCALE);
        x_rec        = x_for_sum_reg;

        res_reg      = res_for_sum_reg;
        grad_x_res_0 = grad_x_sum_0;
        grad_x_res_1 = grad_x_sum_1;
        grad_x_res_2 = grad_x_sum_2;
        grad_x_res_3 = grad_x_sum_3;
        res_valid    = true;
    else
        res_reg      = 0;
        grad_x_res_0 = 0;
        grad_x_res_1 = 0;
        grad_x_res_2 = 0;
        grad_x_res_3 = 0;
        res_valid    = false;
    end

    % --- Stage 4: Form partial sums from registered MAC products ---
    if prod_valid
        sum01_reg       = p1_reg + p2_reg;
        sum23_reg       = p3_reg + p4_reg;
        b_for_sum_reg   = b_for_prod_reg;
        x_for_sum_reg   = x_for_prod_reg;
        res_for_sum_reg = res_for_prod_reg;
        grad_x_sum_0    = grad_x_prod_0;
        grad_x_sum_1    = grad_x_prod_1;
        grad_x_sum_2    = grad_x_prod_2;
        grad_x_sum_3    = grad_x_prod_3;
        sum_valid       = true;
    else
        sum01_reg       = 0;
        sum23_reg       = 0;
        b_for_sum_reg   = 0;
        x_for_sum_reg   = 0;
        res_for_sum_reg = 0;
        grad_x_sum_0    = 0;
        grad_x_sum_1    = 0;
        grad_x_sum_2    = 0;
        grad_x_sum_3    = 0;
        sum_valid       = false;
    end

    % --- Stage 5: Multiply using registered w_upd_reg & register products ---
    if mac_src_valid
        p1_reg           = x_for_mac_0 * w_upd_reg(1);
        p2_reg           = x_for_mac_1 * w_upd_reg(2);
        p3_reg           = x_for_mac_2 * w_upd_reg(3);
        p4_reg           = x_for_mac_3 * w_upd_reg(4);
        b_for_prod_reg   = b_upd_reg;
        x_for_prod_reg   = x_rec_for_mac;
        res_for_prod_reg = res_val;
        grad_x_prod_0    = x_for_mac_0;
        grad_x_prod_1    = x_for_mac_1;
        grad_x_prod_2    = x_for_mac_2;
        grad_x_prod_3    = x_for_mac_3;
        prod_valid       = true;
    else
        p1_reg           = 0;
        p2_reg           = 0;
        p3_reg           = 0;
        p4_reg           = 0;
        b_for_prod_reg   = 0;
        x_for_prod_reg   = 0;
        res_for_prod_reg = 0;
        grad_x_prod_0    = 0;
        grad_x_prod_1    = 0;
        grad_x_prod_2    = 0;
        grad_x_prod_3    = 0;
        prod_valid       = false;
    end

    % --- Stage 6: Latch w_upd_reg, b_upd_reg, and inputs for next MAC ---
    for i = 1:NUM_TAPS
        w_upd_reg(i) = w(i);
    end
    b_upd_reg     = b;
    x_for_mac_0   = x_hist(1);
    x_for_mac_1   = x_hist(2);
    x_for_mac_2   = x_hist(3);
    x_for_mac_3   = x_hist(4);
    x_rec_for_mac = x_curr;
    mac_src_valid = true;

    % --- Stage 7: Shift reconstructed history delay line ---
    for i = NUM_TAPS:-1:2
        x_hist(i) = x_hist(i-1);
    end
    x_hist(1) = x_curr;
end