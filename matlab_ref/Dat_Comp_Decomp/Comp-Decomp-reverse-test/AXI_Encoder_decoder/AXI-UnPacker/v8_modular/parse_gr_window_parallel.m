%#codegen
function [q_out, r_out, u_out, is_escape, stop_found, code_len] = ...
    parse_gr_window_parallel(top_window, k_in)
% PARSE_GR_WINDOW_PARALLEL Runs unary scan (Stage 2) and candidate payload
% extraction (Stage 3) in parallel from an MSB-aligned uint32 top_window.

w     = uint32(top_window);
k_val = min(bitand(uint8(k_in), uint8(15)), uint8(8));

% --- Stage 2 (parallel path A): 16-bit leading-zero / stop-bit scan ---
[q_scan, stop_found, is_escape, prefix_len] = scan_unary_q_fast(w);

% --- Stage 3 (parallel path B): concurrent normal & escape extractors ---
% Escape payload: bits [15:5] (11 bits)
u_escape = uint16(bitand(bitshift(w, -int32(5)), uint32(2047)));

% Normal candidates: for each possible q = 0..14, prefix is (q + 1) bits,
% followed by k_val remainder bits (0..8). Compute all 15 in parallel.
r_cands = zeros(15, 1, 'uint8');
if k_val > uint8(0)
    sh_right = uint8(32) - k_val;
    mask_k   = uint32(bitshift(uint32(1), int32(k_val)) - uint32(1));
    for q_idx = 0:14
        p_len = uint8(q_idx + 1);
        shifted = bitshift(w, int32(p_len));
        r_cands(q_idx + 1) = uint8(bitand( ...
            bitshift(shifted, -int32(sh_right)), mask_k));
    end
end

% --- Parallel select ---
if is_escape
    q_out    = uint8(15);
    r_out    = uint8(0);
    u_out    = u_escape;
    code_len = uint8(27);
else
    q_idx    = min(q_scan, uint8(14));
    q_out    = q_scan;
    r_out    = r_cands(double(q_idx) + 1);
    u_out    = uint16(0);
    code_len = prefix_len + k_val;
end
end

function [q_out, stop_found, is_escape, prefix_len] = scan_unary_q_fast(w)
% Unrolled 15-bit leading-zero check (bits 31 down to 17)
found_one = false;
q_u8      = uint8(15);

for idx = uint8(0):uint8(14)
    bit_val = bitand(bitshift(w, -int32(uint8(31) - idx)), uint32(1));
    if (~found_one) && (bit_val == uint32(1))
        q_u8      = idx;
        found_one = true;
    end
end

% Check stop bit at position (31 - q_u8) for normal mode
if found_one
    q_out      = q_u8;
    stop_found = true;
    is_escape  = false;
    prefix_len = q_u8 + uint8(1);
else
    stop_bit   = bitand(bitshift(w, -int32(16)), uint32(1));
    q_out      = uint8(15);
    stop_found = (stop_bit == uint32(1));
    is_escape  = true;
    prefix_len = uint8(16);
end
end