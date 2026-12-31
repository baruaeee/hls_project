function [residual, predicted] = neuron_predictor(x_in, reset)
% NEURON_PREDICTOR Pipelined LMS predictive coding neuron (II = 1).
% Uses MU_STEP = 1/4096 and registers clamped bias (b_next_reg) to break
% the adder + saturation comparator chain while preserving II = 1.

    NUM_TAPS  = 4;
    SCALE_UP  = 4096;    % 2^12
    INV_SCALE = 1/4096;  % 2^-12 (synthesizes to >> 12 wire slice)
    MU_STEP   = 1/4096;  % 2^-12 (synthesizes to >> 12 wire slice)
    W_MAX     = 16384;   % Clamp weights in Q12 (+/- 4.0)
    B_MAX     = 32768;   % Clamp bias

    persistent x_hist w b;
    persistent b_next_reg b_next_valid;
    persistent w_upd_reg b_upd_reg x_for_mac_0 x_for_mac_1 x_for_mac_2 x_for_mac_3 x_curr_for_mac mac_src_valid;
    persistent p1_reg p2_reg p3_reg p4_reg b_for_prod_reg x_for_prod_reg grad_x_prod_0 grad_x_prod_1 grad_x_prod_2 grad_x_prod_3 prod_valid;
    persistent sum01_reg sum23_reg b_for_sum_reg x_for_res_reg grad_x_sum_0 grad_x_sum_1 grad_x_sum_2 grad_x_sum_3 sum_valid;
    persistent res_reg grad_x_res_0 grad_x_res_1 grad_x_res_2 grad_x_res_3 res_valid;
    persistent w_delta_reg b_delta_reg delta_valid;

    x_val = double(x_in);

    if isempty(x_hist) || reset
        x_hist         = zeros(NUM_TAPS, 1);
        w              = zeros(NUM_TAPS, 1);
        w(1)           = SCALE_UP; % 1.0 in Q12
        b              = 0;

        b_next_reg     = 0;
        b_next_valid   = false;

        w_upd_reg      = zeros(NUM_TAPS, 1);
        w_upd_reg(1)   = SCALE_UP; % 1.0 in Q12
        b_upd_reg      = 0;
        x_for_mac_0    = 0;
        x_for_mac_1    = 0;
        x_for_mac_2    = 0;
        x_for_mac_3    = 0;
        x_curr_for_mac = 0;
        mac_src_valid  = false;

        p1_reg         = 0;
        p2_reg         = 0;
        p3_reg         = 0;
        p4_reg         = 0;
        b_for_prod_reg = 0;
        x_for_prod_reg = 0;
        grad_x_prod_0  = 0;
        grad_x_prod_1  = 0;
        grad_x_prod_2  = 0;
        grad_x_prod_3  = 0;
        prod_valid     = false;

        sum01_reg      = 0;
        sum23_reg      = 0;
        b_for_sum_reg  = 0;
        x_for_res_reg  = 0;
        grad_x_sum_0   = 0;
        grad_x_sum_1   = 0;
        grad_x_sum_2   = 0;
        grad_x_sum_3   = 0;
        sum_valid      = false;

        res_reg        = 0;
        grad_x_res_0   = 0;
        grad_x_res_1   = 0;
        grad_x_res_2   = 0;
        grad_x_res_3   = 0;
        res_valid      = false;

        w_delta_reg    = zeros(NUM_TAPS, 1);
        b_delta_reg    = 0;
        delta_valid    = false;
    end

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    predicted = 0;
    residual  = 0;

    % --- Stage 0: Commit pre-clamped b_next_reg ---
    if b_next_valid
        b = b_next_reg;
    end

    % --- Stage 1: Compute clamped b_next_reg & commit weights w ---
    if delta_valid
        B_MAX_D = 32768;
        W_MAX_D = 16384;

        b_cand = b + b_delta_reg;
        if b_cand > B_MAX_D
            b_cand = B_MAX_D;
        elseif b_cand < -B_MAX_D
            b_cand = -B_MAX_D;
        end
        b_next_reg = b_cand;

        for i = 1:NUM_TAPS
            w_cand = w(i) + w_delta_reg(i);
            if w_cand > W_MAX_D
                w_cand = W_MAX_D;
            elseif w_cand < -W_MAX_D
                w_cand = -W_MAX_D;
            end
            w(i) = w_cand;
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

    % --- Stage 3: Compute prediction & residual from registered sums ---
    if sum_valid
        acc          = b_for_sum_reg + (sum01_reg + sum23_reg);
        predicted    = floor(acc * INV_SCALE);
        residual     = x_for_res_reg - predicted;

        res_reg      = residual;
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
        sum01_reg     = p1_reg + p2_reg;
        sum23_reg     = p3_reg + p4_reg;
        b_for_sum_reg = b_for_prod_reg;
        x_for_res_reg = x_for_prod_reg;
        grad_x_sum_0  = grad_x_prod_0;
        grad_x_sum_1  = grad_x_prod_1;
        grad_x_sum_2  = grad_x_prod_2;
        grad_x_sum_3  = grad_x_prod_3;
        sum_valid     = true;
    else
        sum01_reg     = 0;
        sum23_reg     = 0;
        b_for_sum_reg = 0;
        x_for_res_reg = 0;
        grad_x_sum_0  = 0;
        grad_x_sum_1  = 0;
        grad_x_sum_2  = 0;
        grad_x_sum_3  = 0;
        sum_valid     = false;
    end

    % --- Stage 5: Multiply using registered w_upd_reg & register products ---
    if mac_src_valid
        p1_reg         = x_for_mac_0 * w_upd_reg(1);
        p2_reg         = x_for_mac_1 * w_upd_reg(2);
        p3_reg         = x_for_mac_2 * w_upd_reg(3);
        p4_reg         = x_for_mac_3 * w_upd_reg(4);
        b_for_prod_reg = b_upd_reg;
        x_for_prod_reg = x_curr_for_mac;
        grad_x_prod_0  = x_for_mac_0;
        grad_x_prod_1  = x_for_mac_1;
        grad_x_prod_2  = x_for_mac_2;
        grad_x_prod_3  = x_for_mac_3;
        prod_valid     = true;
    else
        p1_reg         = 0;
        p2_reg         = 0;
        p3_reg         = 0;
        p4_reg         = 0;
        b_for_prod_reg = 0;
        x_for_prod_reg = 0;
        grad_x_prod_0  = 0;
        grad_x_prod_1  = 0;
        grad_x_prod_2  = 0;
        grad_x_prod_3  = 0;
        prod_valid     = false;
    end

    % --- Stage 6: Latch w_upd_reg, b_upd_reg, and inputs for next MAC ---
    for i = 1:NUM_TAPS
        w_upd_reg(i) = w(i);
    end
    b_upd_reg      = b;
    x_for_mac_0    = x_hist(1);
    x_for_mac_1    = x_hist(2);
    x_for_mac_2    = x_hist(3);
    x_for_mac_3    = x_hist(4);
    x_curr_for_mac = x_val;
    mac_src_valid  = true;

    % --- Stage 7: Shift delay line ---
    for i = NUM_TAPS:-1:2
        x_hist(i) = x_hist(i-1);
    end
    x_hist(1) = x_val;
end