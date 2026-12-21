function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE Bounded Golomb-Rice encoder + 32-bit packer (1-cycle target).

Q_MAX = uint8(15);

persistent bit_buf bit_count;

if isempty(bit_buf) || reset
    bit_buf   = uint64(0);
    bit_count = uint8(0);
end

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

q_u8 = uint8(q_in);
r_u8 = uint8(r_in);
k_u8 = uint8(k_in);
u_u16 = uint16(u_in);

if q_u8 < Q_MAX
    code_val = bitor(bitshift(uint32(1), uint32(k_u8)), uint32(r_u8));
    code_len = q_u8 + uint8(1) + k_u8;
else
    code_val = bitor(uint32(2048), uint32(bitand(u_u16, uint16(2047))));
    code_len = uint8(27);
end

shift_amt    = bitand(uint8(64) - bit_count - code_len, uint8(63));
aligned_code = bitshift(uint64(code_val), uint32(shift_amt));
merged_buf   = bitor(bit_buf, aligned_code);
new_count    = bit_count + code_len;

if new_count >= uint8(32)
    tdata_out  = uint32(bitshift(merged_buf, -32));
    tvalid_out = true;
    bit_buf    = bitshift(merged_buf, 32);
    bit_count  = new_count - uint8(32);
    tlast_out  = tlast_in && (bit_count == uint8(0));
elseif tlast_in
    tdata_out  = uint32(bitshift(merged_buf, -32));
    tvalid_out = (new_count > uint8(0));
    tlast_out  = true;
    bit_buf    = uint64(0);
    bit_count  = uint8(0);
else
    tdata_out  = uint32(0);
    tvalid_out = false;
    tlast_out  = false;
    bit_buf    = merged_buf;
    bit_count  = new_count;
end
end