function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE 1-Cycle Bounded Golomb-Rice Codeword Generator + 32-bit AXI-Stream Packer.

Q_MAX = uint8(15);
% Precomputed 2^k table for k = 0..8 (eliminates variable barrel shifter #1)
POW2_LUT = uint16([1, 2, 4, 8, 16, 32, 64, 128, 256]);

persistent bit_buf bit_count;

if isempty(bit_buf) || reset
    bit_buf   = uint64(0);
    bit_count = uint8(0);
end

q_val = uint8(q_in);
r_val = uint16(r_in);
k_val = uint8(k_in);
u_val = uint16(u_in);

% --- 1. Construct Bounded Golomb-Rice Codeword (Max 12 nonzero bits, 27 total len) ---
if q_val < Q_MAX
    % Clamp k_val index to 0..8 (1-based MATLAB index 1..9)
    k_idx    = bitand(k_val, uint8(15)) + uint8(1);
    code_val = bitor(POW2_LUT(k_idx), r_val);
    code_len = q_val + uint8(1) + k_val;
else
    % Escape Mode: [15 zeros] [1 stop bit] [11-bit raw u]
    code_val = bitor(uint16(2048), bitand(u_val, uint16(2047)));
    code_len = uint8(27);
end

% --- 2. Align Codeword into 64-bit Shift Register (MSB-first) ---
shift_amt    = uint8(64) - bit_count - code_len;
aligned_code = bitshift(uint64(code_val), shift_amt);
bit_buf      = bitor(bit_buf, aligned_code);
bit_count    = bit_count + code_len;

% --- 3. Emit 32-bit AXI-Stream Packet When Buffer >= 32 Bits ---
if bit_count >= uint8(32)
    tdata_out  = uint32(bitshift(bit_buf, -32));
    tvalid_out = true;
    bit_buf    = bitshift(bit_buf, 32);
    bit_count  = bit_count - uint8(32);
    tlast_out  = tlast_in && (bit_count == uint8(0));
elseif tlast_in
    tdata_out  = uint32(bitshift(bit_buf, -32));
    tvalid_out = (bit_count > uint8(0));
    tlast_out  = true;
    bit_buf    = uint64(0);
    bit_count  = uint8(0);
else
    tdata_out  = uint32(0);
    tvalid_out = false;
    tlast_out  = false;
end
end