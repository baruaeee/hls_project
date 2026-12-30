function [k_out, k_valid] = calc_rice_k(u_in, u_valid, reset)
% CALC_RICE_K  Backward-adaptive Golomb-Rice parameter estimator (II = 1).
% Option 2: k_next is computed combinationally from the incoming sample,
% so k_reg is valid on the very next cycle (no stall needed downstream).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

WIN_SIZE = uint16(8);
K_MAX    = uint8(8);
INIT_U   = uint16(4);

persistent u_hist win_sum k_reg k_valid_reg;

if isempty(u_hist) || logical(reset)
    u_hist      = repmat(INIT_U, 1, 8);
    win_sum     = uint32(INIT_U) * uint32(WIN_SIZE);
    k_reg       = uint8(2);
    k_valid_reg = true;
end

% 1. Causal average from current window
avg_u = bitshift(win_sum, -3);

% 2. Balanced priority encoder for k in [0..8]
if avg_u >= uint32(64)
    if avg_u >= uint32(128)
        if avg_u >= uint32(256)
            k_next = uint8(8);
        else
            k_next = uint8(7);
        end
    else
        k_next = uint8(6);
    end
elseif avg_u >= uint32(8)
    if avg_u >= uint32(16)
        if avg_u >= uint32(32)
            k_next = uint8(5);
        else
            k_next = uint8(4);
        end
    else
        k_next = uint8(3);
    end
else
    if avg_u >= uint32(2)
        if avg_u >= uint32(4)
            k_next = uint8(2);
        else
            k_next = uint8(1);
        end
    else
        k_next = uint8(0);
    end
end

if k_next > K_MAX
    k_next = K_MAX;
end

% 3. Update window and register k_next on a valid sample.
%    Because k_next is computed from the *old* window, k_reg becomes
%    valid for the next codeword on the very next cycle.
if logical(u_valid)
    u_val  = uint16(u_in);
    oldest = u_hist(8);

    win_sum = win_sum + uint32(u_val) - uint32(oldest);

    coder.hdl.loopspec('unroll');
    for i = 8:-1:2
        u_hist(i) = u_hist(i-1);
    end
    u_hist(1) = u_val;

    k_reg = k_next;
end

k_valid_reg = true;

k_out   = k_reg;
k_valid = k_valid_reg;
end