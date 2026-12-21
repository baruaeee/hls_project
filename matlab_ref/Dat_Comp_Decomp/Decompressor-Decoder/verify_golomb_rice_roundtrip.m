function verify_golomb_rice_roundtrip()
rng(42);
N = 128;

q_vec     = uint8(randi([0, 18], 1, N));
k_vec     = uint8(randi([0, 8], 1, N));
u_vec     = uint16(randi([0, 2047], 1, N));
r_vec     = zeros(1, N, 'uint8');
tlast_vec = false(1, N);

for i = 1:N
    max_r    = uint8(2^double(k_vec(i)) - 1);
    r_vec(i) = uint8(randi([0, double(max_r)]));
end
tlast_vec(N) = true;

golomb_rice_encode(0, 0, 0, 0, false, true);
golomb_rice_decode(0, 0, false, 0, 0, 0, true);

rec_q   = zeros(1, N, 'uint8');
rec_r   = zeros(1, N, 'uint8');
rec_u   = zeros(1, N, 'uint16');
dec_idx = 0;

fifo_q = zeros(1, 0, 'uint8');
fifo_k = zeros(1, 0, 'uint8');
fifo_u = zeros(1, 0, 'uint16');

for i = 1:N
    fifo_q(end+1) = q_vec(i); %#ok<AGROW>
    fifo_k(end+1) = k_vec(i); %#ok<AGROW>
    fifo_u(end+1) = u_vec(i); %#ok<AGROW>

    [tdata, tvalid, tlast] = golomb_rice_encode( ...
        q_vec(i), r_vec(i), k_vec(i), u_vec(i), tlast_vec(i), false);

    if tvalid
        if tlast
            rem_bits = sum(sym_lens(q_vec(1:i), k_vec(1:i))) - ...
                sum(sym_lens(rec_q(1:dec_idx), k_vec(1:dec_idx)));
            n_bits = uint8(min(32, max(0, rem_bits)));
        else
            n_bits = uint8(32);
        end

        first_beat = true;
        while ~isempty(fifo_q) && dec_idx < N
            [qo, ro, uo, vld] = golomb_rice_decode( ...
                tdata, n_bits, tvalid && first_beat, ...
                fifo_k(1), fifo_q(1), fifo_u(1), false);
            first_beat = false;
            if ~vld
                break;
            end
            dec_idx = dec_idx + 1;
            rec_q(dec_idx) = qo;
            rec_r(dec_idx) = ro;
            rec_u(dec_idx) = uo;
            fifo_q(1) = [];
            fifo_k(1) = [];
            fifo_u(1) = [];
        end
    end
end

err_q = max(abs(double(q_vec) - double(rec_q)));
err_r = max(abs(double(r_vec) - double(rec_r)));
err_u = max(abs(double(u_vec) - double(rec_u)));

fprintf('Decoded %d/%d symbols | Max err: q=%.2f, r=%.2f, u=%.2f\n', ...
    dec_idx, N, err_q, err_r, err_u);
assert(dec_idx == N && err_q == 0 && err_r == 0 && err_u == 0, ...
    'Lossless round-trip failed!');
end

function lens = sym_lens(qs, ks)
lens = zeros(size(qs));
for m = 1:numel(qs)
    if qs(m) < 15
        lens(m) = double(qs(m)) + 1 + double(ks(m));
    else
        lens(m) = 27;
    end
end
end