function [top32_window, avail_bits, tready_out, saw_tlast] = ...
    axi_bit_reservoir(tdata_in, tvalid_in, tlast_in, consume_bits, consume_valid, reset)
persistent bit_buf avail_cnt last_flag;
if isempty(bit_buf) || reset
    bit_buf   = uint64(0);
    avail_cnt = uint8(0);
    last_flag = false;
end
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

buf_next   = bit_buf;
avail_next = avail_cnt;
last_next  = last_flag;

% Consume previously decoded codeword first (bounded to 0..27 -> 5 bits)
if consume_valid
    c_bits = bitand(uint8(consume_bits), uint8(31));
    if c_bits <= avail_next
        buf_next   = bitshift(buf_next, int32(c_bits));
        avail_next = avail_next - c_bits;
    end
end

% Accept new 32-bit word only when <= 32 bits remain so shift_left >= 0
can_accept = (avail_next <= uint8(32));
tready_out = can_accept;

if logical(tvalid_in) && can_accept
    shift_left = bitand(uint8(32) - avail_next, uint8(63));
    buf_next   = bitor(buf_next, bitshift(uint64(uint32(tdata_in)), int32(shift_left)));
    avail_next = avail_next + uint8(32);
    if logical(tlast_in)
        last_next = true;
    end
end

bit_buf      = buf_next;
avail_cnt    = avail_next;
last_flag    = last_next;
top32_window = uint32(bitshift(buf_next, -32));
avail_bits   = avail_next;
saw_tlast    = last_next;
end
