% tb_feeder_compressed_stream.m - Verify Block 1 (axi_stream_bit_feeder)
% using compressed_stream_2.txt as the 32-bit AXI-Stream input words.
clear; clc;

words = uint32(load('compressed_stream.txt'));
words = words(:);
num_words = numel(words);

% Expected MSB-first bit stream from the 32-bit words
exp_bits = zeros(num_words * 32, 1, 'uint8');
for i = 1:num_words
    for b = 0:31
        exp_bits((i - 1) * 32 + b + 1) = uint8( ...
            bitand(bitshift(words(i), -int32(31 - b)), uint32(1)));
    end
end

rx_bits = zeros(numel(exp_bits), 1, 'uint8');
rx_idx  = 0;
w_idx   = 1;

step_sizes = uint8([1, 2, 5, 9, 13, 19, 27]);
step_idx   = 1;

prev_top_w = uint32(0);
prev_avail = uint8(0);
prev_w_vld = false;

max_cycles = numel(exp_bits) * 4 + 100;

for cyc = 1:max_cycles
    rst = (cyc == 1);

    do_cons = (~rst) && prev_w_vld && (prev_avail > uint8(0)) && (rx_idx < numel(exp_bits));
    take_bits = uint8(0);
    if do_cons
        want_bits = step_sizes(step_idx);
        step_idx  = mod(step_idx, numel(step_sizes)) + 1;
        rem_bits  = uint8(min(uint32(numel(exp_bits) - rx_idx), uint32(255)));
        take_bits = min([want_bits, prev_avail, rem_bits]);

        for b = uint8(0):(take_bits - uint8(1))
            rx_idx = rx_idx + 1;
            rx_bits(rx_idx) = uint8( ...
                bitand(bitshift(prev_top_w, -int32(31 - b)), uint32(1)));
        end
    end

    avail_pre_cons = prev_avail;
    if rst
        avail_pre_cons = uint8(0);
    end
    can_accept_now = (~rst) && (avail_pre_cons <= uint8(32)) && (w_idx <= num_words);

    td_in = uint32(0);
    tv_in = false;
    tl_in = false;
    if can_accept_now
        td_in = words(w_idx);
        tv_in = true;
        tl_in = (w_idx == num_words);
    end

    [top_w, avail, tready, w_vld, ~] = axi_stream_bit_feeder( ...
        td_in, tv_in, tl_in, do_cons, take_bits, rst);

    if tv_in && tready
        w_idx = w_idx + 1;
    end

    prev_top_w = top_w;
    prev_avail = avail;
    prev_w_vld = w_vld;

    if (rx_idx == numel(exp_bits)) && (w_idx > num_words)
        break;
    end
end

assert(rx_idx == numel(exp_bits), 'Received %d of %d bits.', rx_idx, numel(exp_bits));
assert(isequal(rx_bits, exp_bits), 'Bit mismatch against compressed_stream.txt!');
fprintf('PASS: Verified all %d bits across %d words from compressed_stream.txt.\n', ...
    numel(exp_bits), num_words);