function tb_calc_rice_k_f2f()
% Minimal testbench: single call site, fixed input types
u_in = uint16(0);
u_valid = false;
reset = true;

% Reset
k_out = calc_rice_k(u_in, u_valid, reset);

% Sweep a range of uint16 values to cover data range
for i = 1:256
    u_in = uint16(i * 16);  % 0..4096 range
    u_valid = true;
    reset = false;
    k_out = calc_rice_k(u_in, u_valid, reset);
end

% Reset again
u_in = uint16(0);
u_valid = false;
reset = true;
k_out = calc_rice_k(u_in, u_valid, reset);
end