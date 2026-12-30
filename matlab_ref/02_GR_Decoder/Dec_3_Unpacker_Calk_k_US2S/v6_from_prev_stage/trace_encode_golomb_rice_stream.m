function [bits, tr] = trace_encode_golomb_rice_stream(u_vec, mode)
if nargin < 2
    mode = 'lag0';
end

n = numel(u_vec);
u_hist  = uint16(4 * ones(1, 8));
win_sum = uint32(32);
k_reg   = uint8(2);
bits    = uint8([]);

tr.u_val     = zeros(n, 1, 'uint16');
tr.k_used    = zeros(n, 1, 'uint8');
tr.avg_u     = zeros(n, 1, 'uint32');
tr.win_sum   = zeros(n, 1, 'uint32');
tr.bit_start = zeros(n, 1, 'double');
tr.bit_end   = zeros(n, 1, 'double');
tr.n_bits    = zeros(n, 1, 'double');

for i = 1:n
    avg_before = bitshift(win_sum, -3);
    if strcmp(mode, 'reg1')
        k = k_reg;
    else
        k = compute_k_no_break(avg_before);
    end

    u_val = bitand(uint16(u_vec(i)), uint16(2047));
    q = bitshift(u_val, -int32(k));

    if q >= uint16(15)
        unary = [zeros(1, 15, 'uint8'), uint8(1)];
        esc   = uint8(bitget(uint32(u_val), 11:-1:1));
        sym_bits = [unary, esc];
    else
        unary = [zeros(1, double(q), 'uint8'), uint8(1)];
        if k > uint8(0)
            r = bitand(u_val, uint16(bitshift(uint32(1), int32(k)) - 1));
            rem_bits = uint8(bitget(uint32(r), double(k):-1:1));
        else
            rem_bits = uint8([]);
        end
        sym_bits = [unary, rem_bits];
    end

    tr.u_val(i)     = u_val;
    tr.k_used(i)    = k;
    tr.avg_u(i)     = avg_before;
    tr.win_sum(i)   = win_sum;
    tr.bit_start(i) = numel(bits) + 1;
    bits            = [bits, sym_bits]; %#ok<AGROW>
    tr.bit_end(i)   = numel(bits);
    tr.n_bits(i)    = numel(sym_bits);

    oldest  = u_hist(8);
    u_hist  = [u_val, u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_val);

    if strcmp(mode, 'reg1')
        avg_after = bitshift(win_sum, -3);
        k_reg = compute_k_no_break(avg_after);
    end
end
end
function k_out = compute_k_no_break(avg_u)
u = uint32(avg_u);
found = false;
k_out = uint8(0);
for b = 8:-1:0
    if ~found && (bitget(u, b + 1) ~= 0)
        k_out = uint8(b);
        found = true;
    end
end
if k_out > uint8(8)
    k_out = uint8(8);
end
end