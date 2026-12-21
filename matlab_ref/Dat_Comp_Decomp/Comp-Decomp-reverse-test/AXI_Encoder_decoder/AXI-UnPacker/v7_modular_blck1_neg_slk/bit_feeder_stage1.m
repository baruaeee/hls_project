function [msb_window_32, avail_out, tready_out, end_of_stream] = bit_feeder_stage1( ...
    tdata_in, tvalid_in, tlast_in, consume_bits, consume_valid, reset)
% BIT_FEEDER_STAGE1 Registered-tready 64-bit MSB-aligned bit feeder for 100 MHz Zynq-7010.

persistent buf64 avail_u8 eof_latched;

if isempty(buf64) || reset
    buf64       = uint64(0);
    avail_u8    = uint8(0);
    eof_latched = false;
end

% Backpressure directly from registered state before this cycle's accept
can_accept    = (~eof_latched) && (avail_u8 <= uint8(32));
tready_out    = can_accept;
word_accepted = tvalid_in && can_accept;

req_bits = uint8(consume_bits);
if consume_valid && (req_bits > uint8(0))
    if req_bits > avail_u8
        shl_cons = avail_u8;
    else
        shl_cons = req_bits;
    end
else
    shl_cons = uint8(0);
end

% Parallel availability branches from registered avail_u8
rem_no_acc   = avail_u8 - shl_cons;
rem_with_acc = (avail_u8 + uint8(32)) - shl_cons;

if word_accepted
    avail_next = rem_with_acc;
else
    avail_next = rem_no_acc;
end

% 1. Consume bits via left shift on 64-bit buffer
buf_after_cons = bitshift(buf64, int32(shl_cons));

% 2. Insert incoming 32-bit word at bit position (32 - rem_no_acc), range 0..32
eof_next = eof_latched;
if word_accepted
    ins_pos  = uint8(32) - rem_no_acc;
    w64_pos  = bitshift(uint64(uint32(tdata_in)), int32(ins_pos));
    buf_next = bitor(buf_after_cons, w64_pos);
    if tlast_in
        eof_next = true;
    end
else
    buf_next = buf_after_cons;
end

buf64       = buf_next;
avail_u8    = avail_next;
eof_latched = eof_next;

msb_window_32 = uint32(bitshift(buf64, -32));
avail_out     = avail_u8;
end_of_stream = eof_latched && (avail_u8 == uint8(0));
end
