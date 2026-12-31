function k = calc_rice_k(u_in, reset)
%#codegen
% CALC_RICE_K Backward-adaptive Rice parameter k over an 8-sample window
% using a constant threshold LUT (replaces cascading icmp/or/and chain).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum initialized lut_k
if isempty(initialized) || logical(reset)
    u_hist      = uint16([4 4 4 4 4 4 4 4]);
    win_sum     = uint16(32);
    lut_k       = build_rice_k_lut();
    initialized = true;
end

u_sat  = uint16(min(uint32(u_in), uint32(2047)));
oldest = u_hist(8);

% Sliding window update (8-tap shift register)
u_hist(2:8) = u_hist(1:7);
u_hist(1)   = u_sat;

sum_next = int32(win_sum) + int32(u_sat) - int32(oldest);
if sum_next < 0
    win_sum = uint16(0);
elseif sum_next > 4095
    win_sum = uint16(4095);
else
    win_sum = uint16(sum_next);
end

% Constant LUT lookup (1-based indexing for MATLAB/HDL Coder compatibility)
% idx = double(win_sum) + 1;
idx = uint16(win_sum) + 1;
k   = uint8(lut_k(idx));
end

function lut = build_rice_k_lut()
% Builds the 4096-entry k lookup matching thresholds:
%   mean = win_sum / 8
%   k = 0 if mean < 1       (win_sum < 8)
%   k = 1 if mean < 2       (win_sum < 16)
%   k = 2 if mean < 4       (win_sum < 32)
%   k = 3 if mean < 8       (win_sum < 64)
%   k = 4 if mean < 16      (win_sum < 128)
%   k = 5 if mean < 32      (win_sum < 256)
%   k = 6 if mean < 64      (win_sum < 512)
%   k = 7 if mean < 128     (win_sum < 1024)
%   k = 8 otherwise         (win_sum >= 1024)

lut = zeros(1, 4096, 'uint8');
bounds = [8, 16, 32, 64, 128, 256, 512, 1024];
for s = 0:4095
    k_val = uint8(8);
    for b = 1:numel(bounds)
        if s < bounds(b)
            k_val = uint8(b - 1);
            break;
        end
    end
    lut(s + 1) = k_val;
end
end
