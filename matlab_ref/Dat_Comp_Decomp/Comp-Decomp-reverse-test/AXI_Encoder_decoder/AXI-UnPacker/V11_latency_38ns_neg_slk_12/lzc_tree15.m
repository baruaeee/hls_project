function [found, idx_out] = lzc_tree15(bits)
[h1_1, i1_1] = prio2(bits(1),  bits(2),  uint8(0));
[h1_2, i1_2] = prio2(bits(3),  bits(4),  uint8(2));
[h1_3, i1_3] = prio2(bits(5),  bits(6),  uint8(4));
[h1_4, i1_4] = prio2(bits(7),  bits(8),  uint8(6));
[h1_5, i1_5] = prio2(bits(9),  bits(10), uint8(8));
[h1_6, i1_6] = prio2(bits(11), bits(12), uint8(10));
[h1_7, i1_7] = prio2(bits(13), bits(14), uint8(12));
h1_8 = bits(15); i1_8 = uint8(14);

[h2_1, i2_1] = prio_pair(h1_1, i1_1, h1_2, i1_2);
[h2_2, i2_2] = prio_pair(h1_3, i1_3, h1_4, i1_4);
[h2_3, i2_3] = prio_pair(h1_5, i1_5, h1_6, i1_6);
[h2_4, i2_4] = prio_pair(h1_7, i1_7, h1_8, i1_8);

[h3_1, i3_1] = prio_pair(h2_1, i2_1, h2_2, i2_2);
[h3_2, i3_2] = prio_pair(h2_3, i2_3, h2_4, i2_4);

[found, idx_out] = prio_pair(h3_1, i3_1, h3_2, i3_2);
end

function [has_one, idx] = prio2(b0, b1, base_idx)
if b0
    has_one = true; idx = base_idx;
elseif b1
    has_one = true; idx = base_idx + uint8(1);
else
    has_one = false; idx = base_idx;
end
end

function [has_one, idx] = prio_pair(h_lo, i_lo, h_hi, i_hi)
if h_lo
    has_one = true; idx = i_lo;
elseif h_hi
    has_one = true; idx = i_hi;
else
    has_one = false; idx = i_hi;
end
end