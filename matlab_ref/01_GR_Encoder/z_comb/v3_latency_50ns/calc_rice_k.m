function k_out = calc_rice_k(u_in, reset)
% CALC_RICE_K Fixed-point, timing-friendly Golomb-Rice parameter estimator.
%
% Backward-adaptive: estimates k from the previous 8 samples so decoder and
% encoder track the exact same parameter without side-channel overhead.
%
% Key timing/fixed-point changes vs. floating-point version:
%   - Pure uint32/uint8 fixed-point math (no double, no floor(win_sum * 1/8)).
%   - Explicit arithmetic right shift by 3 (avg_u = bitshift(win_sum, -3)).
%   - Registers k_out (1-cycle latency) to break combinational chains into
%     downstream predictor / Rice-packer logic.
%   - Keeps the 8-tap sliding window unrolled cleanly.

WIN_SIZE = uint8(8);   % Power-of-2 window length (2^3)
K_MAX    = uint8(8);   % Upper bound on Rice parameter k

persistent u_hist win_sum k_reg;

u_val = uint32(u_in);
rst   = logical(reset);

if isempty(u_hist) || rst
    % Initialize window with 4 per tap -> initial win_sum = 32, avg_u = 4, k = 2
    u_hist  = repmat(uint32(4), WIN_SIZE, 1);
    win_sum = uint32(32);
    k_reg   = uint8(2);
end

% Output registered value from previous cycle (breaks critical path)
k_out = k_reg;

% 1. Running mean of PAST window samples (shift right by 3 = / 8)
avg_u = bitshift(win_sum, -3);

% 2. Priority encoder: select k such that 2^k <= avg_u < 2^(k+1), clamped to K_MAX
if avg_u >= uint32(256)
    k_next = uint8(8);
elseif avg_u >= uint32(128)
    k_next = uint8(7);
elseif avg_u >= uint32(64)
    k_next = uint8(6);
elseif avg_u >= uint32(32)
    k_next = uint8(5);
elseif avg_u >= uint32(16)
    k_next = uint8(4);
elseif avg_u >= uint32(8)
    k_next = uint8(3);
elseif avg_u >= uint32(4)
    k_next = uint8(2);
elseif avg_u >= uint32(2)
    k_next = uint8(1);
else
    k_next = uint8(0);
end

if k_next > K_MAX
    k_next = K_MAX;
end

% 3. Update sliding window sum & shift register for NEXT sample
oldest  = u_hist(WIN_SIZE);
win_sum = win_sum + u_val - oldest;

coder.hdl.loopspec('unroll');
for i = WIN_SIZE:-1:2
    u_hist(i) = u_hist(i - 1);
end
u_hist(1) = u_val;

% Register k_next for next cycle's output
k_reg = k_next;
end
