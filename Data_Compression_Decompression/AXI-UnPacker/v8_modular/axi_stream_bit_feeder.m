function [top_window, avail_bits, tready_out, window_valid, eof_stream] = ...
    axi_stream_bit_feeder(tdata_in, tvalid_in, tlast_in, consume_en, consume_cnt, reset)
% AXI_STREAM_BIT_FEEDER Block 1: 32-bit MSB-first AXI-Stream input feeder
% and 64-bit MSB-aligned bit buffer (100 MHz timing-safe).

persistent buf64 avail_u8 eof_latched;

if isempty(buf64) || reset
    buf64       = uint64(0);
    avail_u8    = uint8(0);
    eof_latched = false;
end

% Backpressure: accept a 32-bit word whenever <= 32 bits are currently buffered
can_accept    = (~eof_latched) && (avail_u8 <= uint8(32));
tready_out    = can_accept;
word_accepted = tvalid_in && can_accept;

% Clamp consume_cnt to 0..27 (5-bit range)
c_in = bitand(uint8(consume_cnt), uint8(31));
if c_in > uint8(27)
    c_in = uint8(27);
end

if consume_en && (c_in > uint8(0))
    if c_in > avail_u8
        shl_cons = avail_u8;
    else
        shl_cons = c_in;
    end
else
    shl_cons = uint8(0);
end

% 1. Consume bits (bounded 0..27 left shift on 64-bit buffer)
shl_amt        = bitand(shl_cons, uint8(31));
buf_after_cons = bitshift(buf64, int32(shl_amt));

% 2. Single-adder update for avail_u8 (breaks the sub -> mux -> add -> mux chain)
avail_after_cons = avail_u8 - shl_amt;
if word_accepted
    avail_next = (avail_u8 + uint8(32)) - shl_amt;
else
    avail_next = avail_after_cons;
end

% 3. Insert incoming 32-bit word at bit position (32 - avail_after_cons), range 0..32
if word_accepted
    shl_ins  = uint8(32) - bitand(avail_after_cons, uint8(63));
    w64_pos  = bitshift(uint64(uint32(tdata_in)), int32(bitand(shl_ins, uint8(63))));
    buf_next = bitor(buf_after_cons, w64_pos);
    if tlast_in
        eof_latched = true;
    end
else
    buf_next = buf_after_cons;
end

buf64    = buf_next;
avail_u8 = avail_next;

% Drive outputs
top_window   = uint32(bitshift(buf64, -32));
avail_bits   = avail_u8;
window_valid = (avail_u8 > uint8(0));
eof_stream   = eof_latched;
end
