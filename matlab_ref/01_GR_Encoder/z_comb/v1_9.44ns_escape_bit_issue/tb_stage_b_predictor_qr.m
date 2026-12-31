% tb_stage_b_predictor_qr.m
% Verifies Stage B (predictor + ZigZag + calc_rice_k + split_quotient_remainder)
% and prints the first samples so you can inspect (u, k, q, r) before packing.

clear; clc;

x_stim = double(load('stimulus_data.txt')); x_stim = x_stim(:);
N      = numel(x_stim);

has_res_ref = (exist('residuals_data.txt', 'file') == 2);
if has_res_ref
    res_ref = double(load('residuals_data.txt')); res_ref = res_ref(:);
end

clear neuron_predictor calc_rice_k stage_b_predictor_qr;

res_log  = zeros(N, 1);
pred_log = zeros(N, 1);
u_log    = zeros(N, 1, 'uint16');
k_log    = zeros(N, 1, 'uint8');
q_log    = zeros(N, 1, 'uint8');
r_log    = zeros(N, 1, 'uint16');

for n = 1:N
    rst = (n == 1);
    [r_e, u_v, k_v, q_v, r_v, p_v] = stage_b_predictor_qr(x_stim(n), rst);

    res_log(n)  = double(r_e);
    pred_log(n) = double(p_v);
    u_log(n)    = u_v;
    k_log(n)    = k_v;
    q_log(n)    = q_v;
    r_log(n)    = r_v;
end

if has_res_ref
    m = min(N, numel(res_ref));
    fprintf('Residual match : %d/%d (max diff=%g)\n', ...
        sum(res_log(1:m) == res_ref(1:m)), m, max(abs(res_log(1:m) - res_ref(1:m))));
end

% Reconstruct u from (q, k, r) using uint64 to guard against shift/add overflow
k_u64 = min(uint64(k_log), uint64(31));
u_reconstructed = uint64(q_log) .* bitshift(uint64(1), k_u64) + uint64(r_log);
split_mismatches = sum(u_reconstructed ~= uint64(u_log));
fprintf('Split check    : %d/%d exact (q*2^k + r == u)\n', N - split_mismatches, N);
fprintf('k range        : [%d, %d] | max q : %d | escape count (q>=15) : %d\n', ...
    min(k_log), max(k_log), max(q_log), sum(q_log >= 15));

fprintf('\n  n |   res |     u |  k |  q |    r |  q*2^k+r\n');
fprintf('----+-------+-------+----+----+------+----------\n');
for n = 1:min(16, N)
    fprintf('%3d | %5d | %5d | %2d | %2d | %4d | %9d\n', ...
        n, res_log(n), u_log(n), k_log(n), q_log(n), r_log(n), u_reconstructed(n));
end
