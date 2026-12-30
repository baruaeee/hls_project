function k_out = calc_rice_k_dec(u_in, reset)
% CALC_RICE_K_DEC Backward-adaptive Rice parameter estimator (decoder).
% Balanced 3-level adder tree (not left-associative chain).
% Returns uint8 (0..8). Updates window with u_in BEFORE computing k_out,
% so k_out = k[N+1].

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

WIN_SIZE = 8;
INV_WIN  = 1/8;

persistent u_hist win_sum;

u_val = double(u_in);

if isempty(u_hist) || logical(reset)
    u_hist  = repmat(4, WIN_SIZE, 1);
    win_sum = 4 * WIN_SIZE;
end

% ---- 1. Update window FIRST (with current u) ----
oldest  = u_hist(WIN_SIZE);
win_sum = win_sum + u_val - oldest;
for i = WIN_SIZE:-1:2
    u_hist(i) = u_hist(i-1);
end
u_hist(1) = u_val;

% ---- 2. avg_u from UPDATED window ----
avg_u = floor(win_sum * INV_WIN);

% ---- 3. Parallel monotonic comparators ----
ge2   = (avg_u >= 2);
ge4   = (avg_u >= 4);
ge8   = (avg_u >= 8);
ge16  = (avg_u >= 16);
ge32  = (avg_u >= 32);
ge64  = (avg_u >= 64);
ge128 = (avg_u >= 128);
ge256 = (avg_u >= 256);

% ---- 4. BALANCED ADDER TREE (3 levels, NOT 7-level chain) ----
% Level 1: pairs
s01 = uint8(ge2)   + uint8(ge4);
s23 = uint8(ge8)   + uint8(ge16);
s45 = uint8(ge32)  + uint8(ge64);
s67 = uint8(ge128) + uint8(ge256);

% Level 2: quads
s0123 = s01 + s23;
s4567 = s45 + s67;

% Level 3: final sum
k_out = s0123 + s4567;
end