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

% tells the function to remember the values of those variables between
% consecutive function calls instead of erasing them when the function returns.
persistent bit_buf bit_count;

% When MATLAB first declares persistent bit_buf bit_count;, MATLAB
% automatically initializes them to an empty array ([]) before the first function call.
% if the array is empty or reset triggered it defines the data type
if isempty(bit_buf) || reset
    % state registers of the Bit-Packer block
    bit_buf   = uint64(0);  % bit stitching need more then 32 bits
    bit_count = uint8(0);   % 6 bit should be enough (no uint6 in matlab)
end

% Preventing Bit-Shift Truncation (The Main Reason)
% In MATLAB, bitshift(x, k) never expands the bit-width of x—bit discards
% any bits that shift past the top of x's container type
% Even though uint32 is 32 bits in MATLAB, neither HDL Coder, Vitis HLS, nor
% Stratus HLS wastes 32 flip-flops or 32-bit wires for q_val, r_val, or u_val:
% During synthesis, constant propagation and bit-width analysis immediately see that:
% q_val is only compared against 15 (q_val < 15) and added to 1 + k_val (max 27),
% so synthesis trims q_val down to 4–7 bits.
% r_val only uses the bottom 8 bits (k_max = 8).
% u_val is explicitly masked with bitand(u_val, uint32(2047)) (0x7FF),
% so synthesis trims u_val to 11 bits and ties the upper 21 bits to constant 0 (zero gates).
q_val = uint32(q_in);
r_val = uint32(r_in);
k_val = uint8(k_in);
u_val = uint32(u_in);

% --- 1. Construct Bounded Golomb-Rice Codeword (Max 27 bits) ---
if q_val < Q_MAX
    % Normal Mode: [q zeros] [1 stop bit] [k-bit remainder r]
    % Numeric value is simply: (1 << k) | r
    % bitshift(uint32(1), k_val): Takes the number 1 (...0001) and shifts it left by k_val positions.
    % This places the 1 stop bit at bit index k_val, leaving k_val empty 0 slots to its right for the
    % remainder, while all bits to its left are already 0s.
    % bitor(..., r_val): Combines that shifted 1 with the k_val-bit remainder r_val using a bitwise OR.
    % Because r_val only occupies bits 0 through k_val - 1, it drops cleanly into the empty slots to
    % the right of the 1 stop bit without colliding with it.
    % Example (q = 2, k = 3, r = 5):
    % bitshift(uint32(1), 3) => 00001000 (stop bit at bit 3)
    % r_val = 5 => 00000101 (3-bit remainder)
    % bitor result (code_val) => 00001101 (Notice the 00 on the left, 1 in the middle, and 101 on the right).
    code_val = bitor(bitshift(uint32(1), k_val), r_val);
    code_len = uint8(q_val) + uint8(1) + k_val;
else
    % Escape Mode: [15 zeros] [1 stop bit] [11-bit raw u]
    % Numeric value is simply: (1 << 11) | (u & 0x7FF)
    % bitand(u_val, uint32(2047)): 2047 in binary is 0000_0111_1111_1111 (eleven 1s). 
    % Performing a bitwise AND (bitand) masks out everything above bit 10, 
    % isolating the exact bottom 11 bits of u_val (which holds any unsigned integer from 0 to 2047).
    % uint32(2048): 2048 is 2^11, which in binary is 0000_1000_0000_0000 (a single 1 at bit index 11,
    % sitting immediately to the left of the 11-bit mask). This serves as the 1 stop bit.bitor(...):
    % Combines the stop bit at bit 11 with the 11-bit raw u_val in bits 10..0,
    % while all bits from index 12 upward remain 0.
    code_val = bitor(uint32(2048), bitand(u_val, uint32(2047)));
    code_len = uint8(27);
end

% --- 2. Align Codeword into 64-bit Shift Register (MSB-first) ---
% New bits are placed immediately below existing valid bits
shift_amt = uint8(64) - bit_count - code_len;
aligned_code = bitshift(uint64(code_val), shift_amt);
% marge/stitch the new sample back to the previous sample
bit_buf = bitor(bit_buf, aligned_code);
% update the new bit count after merging
bit_count = bit_count + code_len;

% --- 3. Emit 32-bit AXI-Stream Packet When Buffer >= 32 Bits ---
if bit_count >= uint8(32)
    % bitshift(bit_buf, -32) (Logical Right Shift by 32)
    % Before shift (bit_buf):
    % [  Top 32 bits (Ready to send)  |  Bottom 32 bits (Leftover)  ]
    %  63                           32 31                           0
    % After bitshift(bit_buf, -32):
    % [  0000000000000000000000000000  |  Top 32 bits (Ready to send)  ]
    %  63                            32 31                             0
    % uint32(...) (Truncate to 32-Bit Bus Width):
    % Converts the 64-bit result into a 32-bit unsigned integer by
    % keeping bits 31..0 and dropping the upper zero-filled bits (63..32).
    tdata_out  = uint32(bitshift(bit_buf, -32));
    % Asserts the AXI4-Stream TVALID signal (1) for this clock cycle,
    % telling the downstream receiver (e.g., AXI DMA or FIFO) that tdata_out holds a complete,
    % valid 32-bit compressed word that should be sampled on the clock edge.
    tvalid_out = true;
    % Shifts the 64-bit register left by 32 positions (+32). Because the top 32 bits (bits 63..32)
    % were just emitted on tdata_out, they are discarded, and any leftover spillover bits sitting
    % in the lower half (bits 31..0) move straight up to the top of the buffer (bits 63..32),
    % with 0s filling the bottom 32 bits (bits 31..0)
    bit_buf    = bitshift(bit_buf, 32);
    % update new bit count
    bit_count  = bit_count - uint8(32);
    % Determines whether this 32-bit word is the very last word of the entire frame
    % if tlast_1 is '1' and bit count == 0 ('1', no remaining sample), tlasr_out 0 '1'
    tlast_out  = tlast_in && (bit_count == uint8(0));
elseif tlast_in
    % Flush remaining partial bits on final sample (zero-padded in LSBs)
    % Extracts the top 32 bits (bits 63..32) of bit_buf. Because unused lower
    % slots in bit_buf are always kept at 0, the leftover valid bits sit in the
    % upper bits (MSBs) and the remaining unused bits on the right are automatically zero-padded.
    tdata_out  = uint32(bitshift(bit_buf, -32));
    % Asserts TVALID = 1 only if there are actually leftover bits to send (bit_count > 0).
    % (If bit_count == 0 on a dummy flush cycle, tvalid_out stays 0 so an empty word is not transmitted.)
    tvalid_out = (bit_count > uint8(0));
    % Asserts TLAST = 1 on the AXI-Stream output bus, signaling to the downstream DMA or decoder that this
    % is the final 32-bit word of the compressed packet.
    tlast_out  = true;
    % Clears both registers back to 0 so the hardware is cleanly reset and ready for the
    % next frame without needing an external reset pulse.
    bit_buf    = uint64(0);
    bit_count  = uint8(0);
else
    % This branch executes on all standard mid-frame cycles (tlast_in == false) where
    % bit_count < 32—meaning the buffer is still filling up and doesn't have a complete 32-bit word yet
    % Drives 0 on the output bus (ignored by the receiver because TVALID is low).
    tdata_out  = uint32(0);
    % Keeps TVALID = 0 so the downstream AXI DMA/FIFO ignores this clock cycle while
    % bit_buf holds onto its partial bits for the next sample.
    tvalid_out = false;
    tlast_out  = false;
end
end