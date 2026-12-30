function k_out = calc_rice_k(u_in, u_valid, reset)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

WIN_SIZE = uint16(8);
K_MAX    = uint8(8);
INIT_U   = uint16(4);

persistent u_hist win_sum k_reg;

if isempty(u_hist) || logical(reset)
    u_hist  = repmat(INIT_U, 1, 8);
    win_sum = uint32(INIT_U) * uint32(WIN_SIZE);
    k_reg   = uint8(2);
end

% 1) Q output: current k for the sample being decoded right now
k_out = k_reg;

% 2) D input update: update win_sum FIRST, then compute k_next from NEW win_sum
if logical(u_valid) && ~logical(reset)
    u_val   = uint16(u_in);
    oldest  = u_hist(8);
    win_sum = win_sum + uint32(u_val) - uint32(oldest);

    coder.hdl.loopspec('unroll');
    for i = 8:-1:2
        u_hist(i) = u_hist(i-1);
    end
    u_hist(1) = u_val;

    avg_u = bitshift(win_sum, -3);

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
    k_reg = k_next;
end
end
