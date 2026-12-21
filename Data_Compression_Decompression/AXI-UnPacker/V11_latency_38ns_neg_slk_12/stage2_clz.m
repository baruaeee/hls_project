function [q_cnt, found_one, is_escape_cand] = ...
    stage2_clz(win32_in, avail_in)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

Q_MAX = uint8(15);
win_u32 = uint32(win32_in);
avail_u8 = uint8(avail_in);
max_scan = min(avail_u8, Q_MAX);

bits15 = false(1, 15);
for i = 0:14
    b = bitand(bitshift(win_u32, -int32(31 - i)), uint32(1));
    bits15(i + 1) = (b ~= uint32(0)) && (uint8(i) < max_scan);
end

[found, idx] = lzc_tree15(bits15);

if found
    q_cnt = uint8(idx);
else
    q_cnt = max_scan;
end

found_one = found;
is_escape_cand = (q_cnt >= Q_MAX);
end