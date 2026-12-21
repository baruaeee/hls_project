function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_v2(tdata_in, tvalid_in, tlast_in, k_in, reset)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent buf_hi buf_lo avail_bits stream_done

if isempty(buf_hi) || reset
    buf_hi = uint32(0); buf_lo = uint32(0);
    avail_bits = uint8(0); stream_done = false;
end

w_hi = buf_hi;
w_lo = buf_lo;
w_avail = avail_bits;
w_done = stream_done;

% ---- CLZ on top 15 bits of w_hi (32-bit, fixed-point safe) ----
max_scan = min(w_avail, uint8(15));
bits15 = false(1, 15);
for i = 0:14
    mask = bitshift(uint32(1), uint32(31 - i));
    b = (bitand(w_hi, mask) ~= uint32(0));
    bits15(i + 1) = b && (uint8(i) < max_scan);
end
[found, idx] = lzc_tree15(bits15);
if found
    q_cnt = uint8(idx);
else
    q_cnt = max_scan;
end
is_esc_cand = (q_cnt >= uint8(15));
k_val = bitand(uint8(k_in), uint8(15));

% ---- Decode ----
dec_q = uint8(0);
dec_r = uint8(0);
dec_esc = false;
dec_u_esc = uint16(0);
consume = uint8(0);
dec_vld = false;

if w_avail > uint8(0)
    if is_esc_cand
        if w_avail >= uint8(27)
            stop_bit = bitand(bitshift(w_hi, -int32(16)), uint32(1));
            if stop_bit == uint32(1)
                raw11 = bitand(bitshift(w_hi, -int32(5)), uint32(2047));
                dec_q = uint8(15);
                dec_u_esc = uint16(raw11);
                dec_esc = true;
                consume = uint8(27);
                dec_vld = true;
            end
        end
    elseif found
        req = q_cnt + uint8(1) + k_val;
        if w_avail >= req
            rem_val = uint8(0);
            if k_val > uint8(0)
                mask = bitshift(uint32(1), uint32(k_val)) - uint32(1);
                rem_val = uint8(bitand(bitshift(w_hi, -int32(32 - int32(req))), mask));
            end
            dec_q = q_cnt;
            dec_r = rem_val;
            consume = req;
            dec_vld = true;
        end
    end
end

% ---- Output (uint16, 12 bits needed for normal path) ----
if dec_vld
    if dec_esc
        u_rec = uint16(dec_u_esc);
    else
        u_rec = uint16(bitor(bitshift(uint16(dec_q), int32(k_val)), uint16(dec_r)));
    end
    u_valid = true;
else
    u_rec = uint16(0);
    u_valid = false;
end

% ---- Consume (32-bit shifts) ----
if dec_vld && (consume > uint8(0)) && (w_avail >= consume)
    c = consume;
    carry = bitshift(w_lo, -int32(32 - c));
    w_hi = bitor(bitshift(w_hi, int32(c)), carry);
    w_lo = bitshift(w_lo, int32(c));
    w_avail = w_avail - c;
end

% ---- AXI accept ----
tready_out = (~w_done) && (w_avail <= uint8(32));
if logical(tvalid_in) && tready_out
    if w_avail == uint8(0)
        w_hi = bitor(w_hi, uint32(tdata_in));
    elseif w_avail == uint8(32)
        w_lo = bitor(w_lo, uint32(tdata_in));
    else
        free_hi = uint8(32) - w_avail;
        hi_part = bitshift(uint32(tdata_in), -int32(w_avail));
        lo_part = bitshift(uint32(tdata_in), int32(free_hi));
        w_hi = bitor(w_hi, hi_part);
        w_lo = bitor(w_lo, lo_part);
    end
    w_avail = w_avail + uint8(32);
    if logical(tlast_in)
        w_done = true;
    end
end

buf_hi = w_hi;
buf_lo = w_lo;
avail_bits = w_avail;
stream_done = w_done;
saw_tlast = stream_done;
end