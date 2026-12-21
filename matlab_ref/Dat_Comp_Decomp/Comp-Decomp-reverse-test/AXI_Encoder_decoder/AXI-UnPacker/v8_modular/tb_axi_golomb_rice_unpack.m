% tb_axi_golomb_rice_unpack_scan.m - Verify Block 1 + Block 2 integration
% using compressed_stream.txt.
clear; clc;

words = uint32(load('compressed_stream.txt'));
words = words(:);
num_words = numel(words);
assert(num_words > 0, 'compressed_stream.txt is empty.');

% Expected MSB-first bit stream from compressed_stream.txt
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

% Track previous-cycle feeder outputs to model registered/pipelined visibility
prev_top_w = uint32(0);
prev_avail = uint8(0);
prev_w_vld = false;

scan_events = 0;
escape_cnt  = 0;
max_cycles  = numel(exp_bits) * 4 + 200;

for cyc = 1:max_cycles
    rst = (cyc == 1);

    % Decide whether to consume prefix_len bits from the currently visible window
    do_cons   = false;
    cons_cnt  = uint8(0);
    if (~rst) && prev_w_vld && (prev_avail > uint8(0)) && (rx_idx < numel(exp_bits))
        [q_ref, stop_ref, esc_ref, plen_ref] = scan_unary_q(prev_top_w);
        rem_bits = uint8(min(uint32(numel(exp_bits) - rx_idx), uint32(255)));

        % Bound consumption by available bits and remaining stream bits
        take_bits = min([plen_ref, prev_avail, rem_bits]);
        if take_bits > uint8(0)
            for b = uint8(0):(take_bits - uint8(1))
                rx_idx = rx_idx + 1;
                rx_bits(rx_idx) = uint8( ...
                    bitand(bitshift(prev_top_w, -int32(31 - b)), uint32(1)));
            end
            do_cons  = true;
            cons_cnt = take_bits;
            scan_events = scan_events + 1;
            if esc_ref
                escape_cnt = escape_cnt + 1;
            end

            % Sanity check reference scan outputs are in expected ranges
            assert(q_ref <= uint8(15), 'q_out out of range at cyc %d', cyc);
            assert(plen_ref >= uint8(1) && plen_ref <= uint8(16), ...
                'prefix_len out of range at cyc %d', cyc);
            assert(islogical(stop_ref), 'stop_found must be logical');
        end
    end

    % Backpressure check using pre-consumption availability
    avail_pre = prev_avail;
    if rst
        avail_pre = uint8(0);
    end
    can_accept = (~rst) && (avail_pre <= uint8(32)) && (w_idx <= num_words);

    td_in = uint32(0);
    tv_in = false;
    tl_in = false;
    if can_accept
        td_in = words(w_idx);
        tv_in = true;
        tl_in = (w_idx == num_words);
    end

    [q_out, stop_found, is_escape, prefix_len, ...
     top_w, avail, tready, w_vld, eof_s] = axi_golomb_rice_unpack( ...
        td_in, tv_in, tl_in, do_cons, cons_cnt, rst);

    if tv_in && tready
        w_idx = w_idx + 1;
    end

    % Verify gated outputs match scan_unary_q(top_w) when window_valid is high
    if w_vld
        [q_exp, stop_exp, esc_exp, plen_exp] = scan_unary_q(top_w);
        assert(q_out == q_exp && stop_found == stop_exp && ...
               is_escape == esc_exp && prefix_len == plen_exp, ...
               'Scan mismatch at cycle %d', cyc);
    else
        assert(q_out == uint8(0) && ~stop_found && ~is_escape && prefix_len == uint8(0), ...
               'Outputs not gated when window_valid==0 at cycle %d', cyc);
    end

    prev_top_w = top_w;
    prev_avail = avail;
    prev_w_vld = w_vld;

    if (rx_idx == numel(exp_bits)) && (w_idx > num_words) && ~w_vld && eof_s
        break;
    end
end

assert(rx_idx == numel(exp_bits), 'Consumed %d of %d bits.', rx_idx, numel(exp_bits));


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

fprintf('cyc=%d rx_idx=%d take=%d prev_avail=%d top_w=%08X tready=%d w_vld=%d\n', ...
    cyc, rx_idx, take_bits, prev_avail, prev_top_w, tready, w_vld);

idx_diff = find(rx_bits ~= exp_bits, 1, 'first');
if ~isempty(idx_diff)
    word_idx = ceil(idx_diff / 32);
    bit_in_w = mod(idx_diff - 1, 32);
    fprintf('First mismatch at bit %d (word %d, bit %d): rx=%d exp=%d, rx_idx=%d/%d\n', ...
        idx_diff, word_idx, bit_in_w, rx_bits(idx_diff), exp_bits(idx_diff), rx_idx, numel(exp_bits));
end

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%



assert(isequal(rx_bits, exp_bits), 'Bit mismatch against compressed_stream.txt!');
fprintf('PASS: %d words (%d bits) verified; %d prefix scans (%d escapes).\n', ...
    num_words, numel(exp_bits), scan_events, escape_cnt);
