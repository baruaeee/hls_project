function [residual, predicted] = neuron_predictor(x_in, reset)
    % NEURON_PREDICTOR Pipelined LMS predictive coding neuron (II = 1).
    
    NUM_TAPS  = 4;
    SCALE_UP  = 4096;    % 2^12
    INV_SCALE = 1/4096;  % 2^-12 (synthesizes to >> 12 wire slice)
    MU_STEP   = 1/2048;  % 2^-11 (synthesizes to >> 11 wire slice)
    W_MAX     = 16384;   % Clamp weights in Q12 (+/- 4.0)
    B_MAX     = 32768;   % Clamp bias
    
    persistent x_hist w b;
    persistent sum01_reg sum23_reg b_for_sum_reg x_for_res_reg mac_valid;
    persistent res_reg grad_x_stage1 grad_x_stage2 res_valid;
    persistent w_delta_reg b_delta_reg delta_valid;
    
    x_val = double(x_in);
    
    if isempty(x_hist) || reset
        x_hist        = zeros(NUM_TAPS, 1);
        w             = zeros(NUM_TAPS, 1);
        w(1)          = SCALE_UP; % 1.0 in Q12
        b             = 0;
    
        sum01_reg     = 0;
        sum23_reg     = 0;
        b_for_sum_reg = 0;
        x_for_res_reg = 0;
        mac_valid     = false;
    
        res_reg       = 0;
        grad_x_stage1 = zeros(NUM_TAPS, 1);
        grad_x_stage2 = zeros(NUM_TAPS, 1);
        res_valid     = false;
    
        w_delta_reg   = zeros(NUM_TAPS, 1);
        b_delta_reg   = 0;
        delta_valid   = false;
    end
    
    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");
    
    predicted = 0;
    residual  = 0;
    
    % --- Stage 1: Commit clamped weight & bias deltas ---
    if delta_valid
        b = max(min(b + b_delta_reg, B_MAX), -B_MAX);
        for i = 1:NUM_TAPS
            w(i) = max(min(w(i) + w_delta_reg(i), W_MAX), -W_MAX);
        end
    end
    
    % --- Stage 2: Compute LMS gradient products from registered residual ---
    if res_valid
        b_delta_reg = floor((res_reg * SCALE_UP) * MU_STEP);
        for i = 1:NUM_TAPS
            grad_i         = res_reg * grad_x_stage2(i);
            w_delta_reg(i) = floor(grad_i * MU_STEP);
        end
        delta_valid = true;
    else
        b_delta_reg = 0;
        w_delta_reg = zeros(NUM_TAPS, 1);
        delta_valid = false;
    end
    
    % --- Stage 3: Finish adder tree & register residual (breaks sub -> mul chain) ---
    if mac_valid
        acc       = b_for_sum_reg + (sum01_reg + sum23_reg);
        predicted = floor(acc * INV_SCALE);
        residual  = x_for_res_reg - predicted;
    
        res_reg       = residual;
        grad_x_stage2 = grad_x_stage1;
        res_valid     = true;
    else
        res_reg   = 0;
        res_valid = false;
    end
    
    % --- Stage 4: Parallel tap multiply & partial sums ---
    p1 = x_hist(1) * w(1);
    p2 = x_hist(2) * w(2);
    p3 = x_hist(3) * w(3);
    p4 = x_hist(4) * w(4);
    
    sum01_reg     = p1 + p2;
    sum23_reg     = p3 + p4;
    b_for_sum_reg = b;
    x_for_res_reg = x_val;
    mac_valid     = true;
    grad_x_stage1 = x_hist;
    
    % --- Stage 5: Shift delay line ---
    for i = NUM_TAPS:-1:2
        x_hist(i) = x_hist(i-1);
    end
    x_hist(1) = x_val;
    end