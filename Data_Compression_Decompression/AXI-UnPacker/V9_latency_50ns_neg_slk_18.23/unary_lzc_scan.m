function [q_cnt, found_one, is_escape_cand, win32_out, avail_out] = ...
    unary_lzc_scan(top32_window, avail_bits)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");
Q_MAX = uint8(15);

win_u32   = uint32(top32_window);
avail_u8  = uint8(avail_bits);
max_scan  = min(avail_u8, Q_MAX);

% Extract the 15 candidate bits (MSB = bit 31 -> idx 0, LSB = bit 17 -> idx 14)
% and mask off any positions >= max_scan so out-of-window bits cannot trigger.
valid_mask = lzc_valid_mask15(max_scan);
bits15     = false(1, 15);
for i = 0:14
    b = bitand(bitshift(win_u32, -(31 - i)), uint32(1)) ~= uint32(0);
    bits15(i + 1) = b && valid_mask(i + 1);
end

% Balanced binary reduction tree over the 15 bits:
% Returns (has_one, first_idx) where first_idx is 0..14 for the MSB-most '1'.
[found_one, first_idx] = lzc_tree15(bits15);

if found_one
    q_cnt = uint8(first_idx);
else
    q_cnt = max_scan;
end

is_escape_cand = (q_cnt >= Q_MAX);
win32_out      = win_u32;
avail_out      = avail_u8;
end

function mask15 = lzc_valid_mask15(max_scan)
mask15 = false(1, 15);
for k = 0:14
    mask15(k + 1) = (uint8(k) < max_scan);
end
end

function [found, idx_out] = lzc_tree15(bits)
% Level 1: pairs (7 pairs + 1 leftover bit)
[h1_1, i1_1] = prio2(bits(1),  bits(2),  uint8(0));
[h1_2, i1_2] = prio2(bits(3),  bits(4),  uint8(2));
[h1_3, i1_3] = prio2(bits(5),  bits(6),  uint8(4));
[h1_4, i1_4] = prio2(bits(7),  bits(8),  uint8(6));
[h1_5, i1_5] = prio2(bits(9),  bits(10), uint8(8));
[h1_6, i1_6] = prio2(bits(11), bits(12), uint8(10));
[h1_7, i1_7] = prio2(bits(13), bits(14), uint8(12));
h1_8 = bits(15);
i1_8 = uint8(14);

% Level 2: quads
[h2_1, i2_1] = prio_pair(h1_1, i1_1, h1_2, i1_2);
[h2_2, i2_2] = prio_pair(h1_3, i1_3, h1_4, i1_4);
[h2_3, i2_3] = prio_pair(h1_5, i1_5, h1_6, i1_6);
[h2_4, i2_4] = prio_pair(h1_7, i1_7, h1_8, i1_8);

% Level 3: octets
[h3_1, i3_1] = prio_pair(h2_1, i2_1, h2_2, i2_2);
[h3_2, i3_2] = prio_pair(h2_3, i2_3, h2_4, i2_4);

% Level 4: 15-bit root
[found, idx_out] = prio_pair(h3_1, i3_1, h3_2, i3_2);
end

function [has_one, idx] = prio2(b0, b1, base_idx)
if b0
    has_one = true;
    idx     = base_idx;
elseif b1
    has_one = true;
    idx     = base_idx + uint8(1);
else
    has_one = false;
    idx     = base_idx;
end
end

function [has_one, idx] = prio_pair(h_lo, i_lo, h_hi, i_hi)
if h_lo
    has_one = true;
    idx     = i_lo;
elseif h_hi
    has_one = true;
    idx     = i_hi;
else
    has_one = false;
    idx     = i_hi;
end
end
