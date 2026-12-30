function [residual, predicted] = neuron_predictor(x_in, in_valid, reset)
% ... header unchanged ...

    % ... persistent declarations unchanged ...

    x_val = double(x_in);
    v_val = logical(in_valid);

    if isempty(x_hist) || reset
        % ... init unchanged ...
    end

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    predicted = 0;
    residual  = 0;

    % --- Stage 0: Commit pre-clamped b_next_reg ---
    if b_next_valid
        b = b_next_reg;
    end

    % --- Stage 1: weights commit (already gated by delta_valid) ---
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

    % --- Stage 2: LMS deltas (already gated by res_valid) ---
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

    % --- Stage 3: prediction & residual (already gated by sum_valid) ---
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

    % --- Stage 4: partial sums (already gated by prod_valid) ---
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

    % --- Stage 5: MAC products (gated by mac_src_valid) ---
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

    % --- Stage 6: Latch w_upd_reg, b_upd_reg, inputs for next MAC ---
    % *** CHANGED: gate the MAC source latch on v_val ***
    if v_val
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
    else
        mac_src_valid  = false;
        % hold w_upd_reg / b_upd_reg / x_for_mac_* — do NOT overwrite
    end

    % --- Stage 7: Shift delay line ---
    % *** CHANGED: gate the x_hist shift on v_val ***
    if v_val
        for i = NUM_TAPS:-1:2
            x_hist(i) = x_hist(i-1);
        end
        x_hist(1) = x_val;
    end
end