function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE Bounded Golomb-Rice codeword generator + 32-bit AXI-Stream packer.
% Inputs:
%   q_in, r_in, k_in : Quotient, remainder, and Rice parameter from Steps 4 & 5
%   u_in             : Original unsigned residual (used only when q >= 15 escape triggers)
%   tlast_in         : End-of-frame flag to flush remaining buffered bits
%   reset            : Synchronous reset
% Outputs:
%   tdata_out        : 32-bit packed compressed word (AXI-Stream TDATA)
%   tvalid_out       : High when a full 32-bit word (or final flushed word) is ready (TVALID)
%   tlast_out        : High on the final compressed word of the stream (TLAST)

Q_MAX = 15; % Escape threshold (caps unary length at 15 zeros)

persistent bit_buf bit_count;

if isempty(bit_buf) || reset
    bit_buf   = uint64(0);
    bit_count = uint8(0);
end

q_val = uint32(q_in);
r_val = uint32(r_in);
k_val = uint8(k_in);
u_val = uint32(u_in);

% --- 1. Construct Bounded Golomb-Rice Codeword (Max 27 bits) ---
if q_val < Q_MAX
    % Normal Mode: [q zeros] [1 stop bit] [k-bit remainder r]
    % Numeric value is simply: (1 << k) | r
    code_val = bitor(bitshift(uint32(1), k_val), r_val);
    code_len = uint8(q_val) + uint8(1) + k_val;
else
    % Escape Mode: [15 zeros] [1 stop bit] [11-bit raw u]
    % Numeric value is simply: (1 << 11) | (u & 0x7FF)
    code_val = bitor(uint32(2048), bitand(u_val, uint32(2047)));
    code_len = uint8(27);
end

% --- 2. Align Codeword into 64-bit Shift Register (MSB-first) ---
% New bits are placed immediately below existing valid bits
shift_amt = uint8(64) - bit_count - code_len;
aligned_code = bitshift(uint64(code_val), shift_amt);
bit_buf = bitor(bit_buf, aligned_code);
bit_count = bit_count + code_len;

% --- 3. Emit 32-bit AXI-Stream Packet When Buffer >= 32 Bits ---
if bit_count >= uint8(32)
    tdata_out  = uint32(bitshift(bit_buf, -32));
    tvalid_out = true;
    bit_buf    = bitshift(bit_buf, 32);
    bit_count  = bit_count - uint8(32);
    tlast_out  = tlast_in && (bit_count == uint8(0));
elseif tlast_in
    % Flush remaining partial bits on final sample (zero-padded in LSBs)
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