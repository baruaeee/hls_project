function [win32_out, avail_out, tready_out, stream_done_out] = ...
    stage1_reservoir(tdata_in, tvalid_in, tlast_in, consume_bits, consume_valid, ...
    stream_done_in, reset)
% STAGE1_RESERVOIR AXI word acceptance + bit consumption.
% Two 32-bit halves (buf_hi, buf_lo), MSB-aligned. No 64-bit shifts.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent buf_hi buf_lo avail_bits

if isempty(buf_hi) || reset
    buf_hi = uint32(0);
    buf_lo = uint32(0);
    avail_bits = uint8(0);
end

w_hi = buf_hi;
w_lo = buf_lo;
w_avail = avail_bits;

% ---------- 1. Consume previously decoded bits (0..27) ----------
if consume_valid && (consume_bits > uint8(0)) && (w_avail >= consume_bits)
    c = consume_bits;
    if c >= uint8(32)
        w_hi = w_lo;
        w_lo = uint32(0);
        w_avail = w_avail - uint8(32);
        c = c - uint8(32);
        if c > uint8(0)
            w_hi = bitshift(w_hi, int32(c));
            w_lo = bitshift(w_lo, int32(c));
            w_avail = w_avail - c;
        end
    else
        carry = bitshift(w_lo, -int32(32 - c));
        w_hi = bitor(bitshift(w_hi, int32(c)), carry);
        w_lo = bitshift(w_lo, int32(c));
        w_avail = w_avail - c;
    end
end

% ---------- 2. Accept new AXI word if room ----------
tready_out = (~stream_done_in) && (w_avail <= uint8(32));

if logical(tvalid_in) && tready_out
    if w_avail == uint8(0)
        % Empty buffer: word goes into w_hi directly
        w_hi = bitor(w_hi, uint32(tdata_in));
    elseif w_avail == uint8(32)
        % w_hi full: word goes into w_lo directly
        w_lo = bitor(w_lo, uint32(tdata_in));
    else
        % 0 < w_avail < 32: word STRADDLES the hi/lo boundary.
        % Bottom (32 - w_avail) bits of w_hi get the top (32 - w_avail) bits
        % of the new word; top w_avail bits of w_lo get the bottom w_avail
        % bits of the new word.
        free_hi = uint8(32) - w_avail;   % 1..31
        % Top free_hi bits of tdata_in go into bottom free_hi bits of w_hi
        hi_part = bitshift(uint32(tdata_in), -int32(w_avail));
        % Bottom w_avail bits of tdata_in go into top w_avail bits of w_lo
        lo_part = bitshift(uint32(tdata_in), int32(free_hi));
        w_hi = bitor(w_hi, hi_part);
        w_lo = bitor(w_lo, lo_part);
    end
    w_avail = w_avail + uint8(32);
end

% ---------- 3. Commit ----------
buf_hi = w_hi;
buf_lo = w_lo;
avail_bits = w_avail;

win32_out = buf_hi;
avail_out = avail_bits;

stream_done_out = stream_done_in;
if logical(tvalid_in) && logical(tlast_in) && tready_out
    stream_done_out = true;
end
end