% tb_axi_stream_bit_feeder.m - Standalone unit test for Block 1 (axi_stream_bit_feeder)
clear; clc;

qr_data = load('qr_data.txt');
u_vals  = load('unsigned_residuals.txt');
q_vals  = uint8(qr_data(:, 1));
r_vals  = uint8(qr_data(:, 2));
k_vals  = uint8(qr_data(:, 3));
u_u16   = uint16(u_vals);
N       = length(u_u16);

% Generate packed uint32 words using golomb_rice_encode
words = zeros(N, 1, 'uint32');
w_cnt = 0;
for n = 1:N
    [td, tv, tl] = golomb_rice_encode(q_vals(n), r_vals(n), k_vals(n), u_u16(n), (n == N), (n == 1));
    if tv
        w_cnt = w_cnt + 1;
        words(w_cnt) = td;
    end
    if (n == N) && ~tl
        [td2, tv2, ~] = golomb_rice_encode(uint8(0), uint8(0), uint8(0), uint16(0), true, false);
        if tv2
            w_cnt = w_cnt + 1;
            words(w_cnt) = td2;
        end
    end
end
words = words(1:w_cnt);

% Expected full bit vector from packed 32-bit words
exp_bits = zeros(w_cnt * 32, 1, 'uint8');
for i = 1:w_cnt
    for b = 0:31
        exp_bits((i-1)*32 + b + 1) = uint8(bitand(bitshift(words(i), -int32(31 - b)), uint32(1)));
    end
end

% Stream words into feeder and consume variable chunk sizes (1..27 bits)
rx_bits = zeros(length(exp_bits), 1, 'uint8');
rx_idx  = 0;
w_idx   = 1;

step_sizes = uint8([1, 2, 5, 9, 13, 19, 27]);
step_idx   = 1;

% Keep persistent state of feeder outputs from previous cycle to decide consumption
prev_top_w = uint32(0);
prev_avail = uint8(0);
prev_w_vld = false;

max_cycles = length(exp_bits) * 4 + 50;

for cyc = 1:max_cycles
    rst = (cyc == 1);

    % Decide whether to consume from the bits already visible at the output of prior cycle
    do_cons = (~rst) && prev_w_vld && (prev_avail > uint8(0)) && (rx_idx < length(exp_bits));
    take_bits = uint8(0);
    if do_cons
        want_bits = step_sizes(step_idx);
        step_idx  = mod(step_idx, length(step_sizes)) + 1;
        rem_bits  = uint8(min(uint32(length(exp_bits) - rx_idx), uint32(255)));
        take_bits = min([want_bits, prev_avail, rem_bits]);

        for b = uint8(0):(take_bits - uint8(1))
            rx_idx = rx_idx + 1;
            rx_bits(rx_idx) = uint8(bitand(bitshift(prev_top_w, -int32(31 - b)), uint32(1)));
        end
    end

    % Determine if feeder can accept a word this cycle (based on pre-consumption avail)
    avail_pre_cons = prev_avail;
    if rst
        avail_pre_cons = uint8(0);
    end
    can_accept_now = (~rst) && (avail_pre_cons <= uint8(32)) && (w_idx <= length(words));

    td_in = uint32(0);
    tv_in = false;
    tl_in = false;
    if can_accept_now
        td_in = words(w_idx);
        tv_in = true;
        tl_in = (w_idx == length(words));
    end

    % Single call per cycle: consumes `take_bits` and optionally accepts `td_in`
    [top_w, avail, tready, w_vld, ~] = axi_stream_bit_feeder( ...
        td_in, tv_in, tl_in, do_cons, take_bits, rst);

    if tv_in && tready
        w_idx = w_idx + 1;
    end

    prev_top_w = top_w;
    prev_avail = avail;
    prev_w_vld = w_vld;

    if (rx_idx == length(exp_bits)) && (w_idx > length(words))
        break;
    end
end

assert(rx_idx == length(exp_bits), 'Did not receive all bits: %d vs %d', rx_idx, length(exp_bits));
assert(isequal(rx_bits, exp_bits), 'Bit mismatch in AXI feeder!');
fprintf('PASS: Block 1 feeder preserved all %d bits across %d AXI words.\n', length(exp_bits), length(words));
