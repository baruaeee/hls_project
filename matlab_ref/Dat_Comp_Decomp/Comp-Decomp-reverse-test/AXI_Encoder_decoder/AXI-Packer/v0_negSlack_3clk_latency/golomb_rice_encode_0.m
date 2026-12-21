function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE Fast 1-II Bounded Golomb-Rice Codeword Generator + 32-bit AXI-Stream Packer.

Q_MAX = uint8(15);

persistent bit_buf bit_count;

if isempty(bit_buf) || reset
    bit_buf   = uint64(0);
    bit_count = uint8(0);
end

q_val = uint8(q_in);
r_val = uint16(r_in);
k_val = uint8(k_in);
u_val = uint16(u_in);

% 1. Construct Bounded Golomb-Rice Codeword (Pure combinational 16-bit shift, no ROM)
if q_val < Q_MAX
    code_val = bitor(bitshift(uint16(1), k_val), r_val);
    code_len = q_val + uint8(1) + k_val;
else
    code_val = bitor(uint16(2048), bitand(u_val, uint16(2047)));
    code_len = uint8(27);
end

% 2. Align Codeword into 64-bit Shift Register
shift_amt    = uint8(64) - bit_count - code_len;
merged_buf   = bitor(bit_buf, bitshift(uint64(code_val), shift_amt));
new_count    = bit_count + code_len;

% 3. Emit 32-bit AXI-Stream Packet When Buffer >= 32 Bits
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