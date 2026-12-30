function [u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum k_reg;
if isempty(u_hist) || logical(reset)
    u_hist  = repmat(uint16(4), 1, 8);
    win_sum = uint32(32);
    k_reg   = uint8(2);
end

% 1) Unpack using current committed k_reg (no extra pending_u delay)
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial( ...
    tdata_in, tvalid_in, tlast_in, k_reg, reset);

% 2) Single pure state-update call when a sample is emitted
if logical(u_valid) && ~logical(reset)
    [u_hist, win_sum, k_reg] = calc_rice_k_step(u_rec, u_hist, win_sum);
end
end

function [u_hist_n, win_sum_n, k_n] = calc_rice_k_step(u_in, u_hist, win_sum)
K_MAX = uint8(8);

oldest    = u_hist(8);
win_sum_n = win_sum + uint32(u_in) - uint32(oldest);

u_hist_n = u_hist;
for i = 8:-1:2
    u_hist_n(i) = u_hist(i-1);
end
u_hist_n(1) = uint16(u_in);

avg_u = bitshift(win_sum_n, -3);

if avg_u >= uint32(64)
    if avg_u >= uint32(128)
        if avg_u >= uint32(256), k_n = uint8(8); else, k_n = uint8(7); end
    else
        k_n = uint8(6);
    end
elseif avg_u >= uint32(8)
    if avg_u >= uint32(16)
        if avg_u >= uint32(32), k_n = uint8(5); else, k_n = uint8(4); end
    else
        k_n = uint8(3);
    end
else
    if avg_u >= uint32(2)
        if avg_u >= uint32(4), k_n = uint8(2); else, k_n = uint8(1); end
    else
        k_n = uint8(0);
    end
end

if k_n > K_MAX
    k_n = K_MAX;
end
end
