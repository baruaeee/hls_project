function [q_out, stop_found, is_escape, prefix_len] = scan_unary_q(top_window)
% SCAN_UNARY_Q 15-bit MSB-first priority-encoder tree for unary q (0..14),
% with escape detection (q >= 15) on an MSB-aligned uint32 window.

    w = uint32(top_window);

    % 1. Extract bits 31 down to 17 (indices 1..15 correspond to q = 0..14)
    hit = false(1, 15);
    for idx = 0:14
        bpos = uint32(31 - idx);
        hit(idx + 1) = (bitand(bitshift(w, -int32(bpos)), uint32(1)) == uint32(1));
    end

    % Bit 16 completes the 16-bit prefix check (15 zeros + 1 stop bit at bit 16)
    bit16_one = (bitand(bitshift(w, -int32(16)), uint32(1)) == uint32(1));

    % 2. Parallel prefix OR tree (any_before(k) = OR of hit(1..k-1))
    % Level 1: pairwise OR
    p1 = false(1, 15);
    p1(1) = false;
    for k = 2:15
        p1(k) = hit(k - 1);
    end

    % Level 2: span of 2
    p2 = p1;
    for k = 3:15
        p2(k) = p1(k) || p1(k - 1);
    end

    % Level 3: span of 4
    p3 = p2;
    for k = 5:15
        p3(k) = p2(k) || p2(k - 2);
    end

    % Level 4: span of 8 (covers up to 15 elements)
    any_before = p3;
    for k = 9:15
        any_before(k) = p3(k) || p3(k - 4);
    end

    % 3. Isolate first '1' bit in positions 0..14
    winner = false(1, 15);
    for k = 1:15
        winner(k) = hit(k) && (~any_before(k));
    end

    % 4. Balanced tree reduction for q in 0..14 (4-bit representation)
    % Pairwise reduction: 8 pairs (pair 8 has dummy 0 value, masked by winner(15))
    pair_q   = zeros(1, 8, 'uint8');
    pair_vld = false(1, 8);
    for p = 1:7
        idx_a = uint8(2*p - 2); % even q
        idx_b = uint8(2*p - 1); % odd q
        sel_b = winner(2*p);
        sel_a = winner(2*p - 1);
        pair_vld(p) = sel_a || sel_b;
        if sel_b
            pair_q(p) = idx_b;
        else
            pair_q(p) = idx_a;
        end
    end
    % Last element (idx = 14, q = 14)
    pair_vld(8) = winner(15);
    pair_q(8)   = uint8(14);

    % Quad reduction (4 groups)
    quad_q   = zeros(1, 4, 'uint8');
    quad_vld = false(1, 4);
    for g = 1:4
        v0 = pair_vld(2*g - 1);
        v1 = pair_vld(2*g);
        quad_vld(g) = v0 || v1;
        if v1
            quad_q(g) = pair_q(2*g);
        else
            quad_q(g) = pair_q(2*g - 1);
        end
    end

    % Octet reduction (2 halves)
    half_q   = zeros(1, 2, 'uint8');
    half_vld = false(1, 2);
    for h = 1:2
        v0 = quad_vld(2*h - 1);
        v1 = quad_vld(2*h);
        half_vld(h) = v0 || v1;
        if v1
            half_q(h) = quad_q(2*h);
        else
            half_q(h) = quad_q(2*h - 1);
        end
    end

    % Final root select
    any_0_14 = half_vld(1) || half_vld(2);
    if half_vld(2)
        q_tree = half_q(2);
    else
        q_tree = half_q(1);
    end

    % 5. Escape / stop-bit outputs
    if any_0_14
        q_out      = bitand(q_tree, uint8(15));
        is_escape  = false;
        stop_found = true;
        prefix_len = q_out + uint8(1);
    else
        q_out      = uint8(15);
        is_escape  = true;
        stop_found = bit16_one;
        prefix_len = uint8(16);
    end
end
