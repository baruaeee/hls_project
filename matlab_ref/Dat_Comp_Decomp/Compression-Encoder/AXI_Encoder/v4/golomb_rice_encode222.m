function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
    % GOLOMB_RICE_ENCODE Flattened packing branches to reduce mux depth in HLS.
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
    
    Q_MAX = uint8(15); % Escape threshold (caps unary length at 15 zeros)
    
    % tells the function to remember the values of those variables between
    % consecutive function calls instead of erasing them when the function returns.
    persistent buf_hi buf_lo bit_count;
    
    % When MATLAB first declares persistent bit_buf bit_count;, MATLAB
    % automatically initializes them to an empty array ([]) before the first function call.
    % if the array is empty or reset triggered it defines the data type
    if isempty(buf_hi) || reset
        % state registers of the Bit-Packer block
        % bit stitching need more then 32 bits
        % to get better timing performance divide a 64bit buffer to two 32bit buffer
        buf_hi    = uint32(0);
        buf_lo    = uint32(0);
        bit_count = uint8(0); % 6 bit should be enough (no uint6 in matlab)
    end
    
    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");
    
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
    q_val  = uint8(q_in); % adjust bit number based in input data stream size
    r_val  = uint8(r_in);
    k_val  = uint8(k_in);
    u_val = uint16(u_in);
    
    % --- 1. Construct Bounded Golomb-Rice Codeword (Max 27 bits) ---
    if q_val < Q_MAX
        % Normal Mode: [q zeros] [1 stop bit] [k-bit remainder r]
        % Numeric value is simply: (1 << k) | r
        % bitshift(uint32(1), uint32(k_val)): Takes the number 1 (...0001) and shifts it left by k_val positions.
        % This places the 1 stop bit at bit index k_val, leaving k_val empty 0 slots to its right for the
        % remainder, while all bits to its left are already 0s.
        % bitor(..., uint32(r_val)): Combines that shifted 1 with the k_val-bit remainder r_val using a bitwise OR.
        % Because r_val only occupies bits 0 through k_val - 1, it drops cleanly into the empty slots to
        % the right of the 1 stop bit without colliding with it.
        % Example (q = 2, k = 3, r = 5):
        % bitshift(uint32(1), 3) => 00001000 (stop bit at bit 3)
        % r_val = 5 => 00000101 (3-bit remainder)
        % bitor result (code_val) => 00001101 (Notice the 00 on the left, 1 in the middle, and 101 on the right).
        code_val = bitor(bitshift(uint32(1), uint32(k_val)), uint32(r_val));
        code_len = q_val + uint8(1) + k_val;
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
        code_val = bitor(uint32(2048), uint32(bitand(u_val, uint16(2047))));
        code_len = uint8(27); % 5 bit is enough
    end
    
    % --- 2. Bit Packer (Align Codeword into 64 (32 + 32)-bit Shift Register) ---
    total_bits = bit_count + code_len;
    
    tdata_out  = uint32(0);
    tvalid_out = false;
    tlast_out  = false;
    
    % no-overflow case where the bits already stored in buf_hi plus the new codeword (total_bits)
    % fit within a single 32-bit word (total_bits < 32), so no 32-bit word is ready to emit yet.
    if total_bits < uint8(32)
        % pad_shift is the number of bit positions (0 to 31) that code_val
        % is shifted to the left in binary (bitshift(code_val, int32(pad_shift))).
        % bitand (masking the bits strictly in 5 bits -- 0 ... 31 (32 => 6 bits))
        % if the condition checks when "total_bits == '0'" the result can
        % be 32 => 6 bits (overflow/out of range) which is unwanted.
        % Example:
        % total_bits = 0 (uint8(32) Exceeds 5 Bits)
        % uint8(32) - uint8(0) = 32             (0b0010_0000)
        % uint8(31) =                           (0b0001_1111)
        % ----------------------------------------------------
        % bitand(uint8(32), uint8(31)) = 0      (0b0000_0000)
        % if ever needed a shift of 32 in a 32-bit word, shifting by 32
        % clears a 32-bit register to 0 anyway, whereas bitand(..., 31)
        % guarantees a 5-bit shift control signal).
        pad_shift = bitand(uint8(32) - total_bits, uint8(31));
        % align/marge/stitch the new sample back to the previous sample.
        % pad_shift is always positive for 'total_bit < 32' and no need
        % right shift to adjust spill bits.
        hi_merged = bitor(buf_hi, bitshift(code_val, uint32(pad_shift)));
        if tlast_in % no incoming sample remaining
            % Sends the 32-bit word containing any previously buffered bits
            % plus the newly shifted codeword (hi_merged) out on the AXI-stream-style data port.
            tdata_out  = hi_merged;
            % Marks tdata_out as valid only if at least 1 bit is present (total_bits > 0).
            % If tlast_in arrives when bit_count == 0 and code_len == 0 (total_bits == 0),
            % there are no valid bits to emit, so tvalid_out stays false.
            tvalid_out = (total_bits > uint8(0));
            % Asserts the end-of-frame flag on the output stream so the
            % downstream consumer/decoder knows this word finishes the current frame. 
            tlast_out  = true;
            % Clears the bit buffer and resets the bit counter to 0 so leftover frame
            % bits never leak into the start of the next frame.
            buf_hi     = uint32(0);
            buf_lo     = uint32(0);
            bit_count  = uint8(0);
        % This branch executes on all standard mid-frame cycles (tlast_in == false)
        else
            buf_hi     = hi_merged;
            bit_count  = total_bits;
        end
    elseif total_bits == uint8(32)
        % when the current sample perfectly fits in the 1st buffer ('buf_hi')
        hi_merged  = bitor(buf_hi, code_val);
        tdata_out  = hi_merged;
        tvalid_out = true;
        tlast_out  = tlast_in;
        buf_hi     = uint32(0);
        buf_lo     = uint32(0);
        bit_count  = uint8(0);
    % This block handles the overflow (total_bits > 32) case during bit-packing
    else
        % Calculates how many bits of code_val spill past bit 31 of the current 32-bit word.
        spill_cnt  = total_bits - uint8(32);
        % Shifts code_val right by spill_cnt bits so only the upper bits that fit into the
        % remaining space of buf_hi are ORed in, dropping the overflowing LSBs from this output word.
        % here -uint32(spill_cnt) Does Not Work, because uint32 cannot represent negative numbers,
        % -uint32(2) saturates to uint32(0) (not -2)
        hi_merged  = bitor(buf_hi, bitshift(code_val, -int32(spill_cnt)));
        % Emit the full 32-bit word immediately because total_bits > 32 guarantees the word boundary was crossed.
        tdata_out  = hi_merged;
        tvalid_out = true;
    
        if tlast_in
            % since more overflow bits remain
            tlast_out  = false;
            buf_hi     = uint32(0);
            buf_lo     = uint32(0);
            bit_count  = uint8(0);
        else
            lo_shift   = bitand(uint8(32) - spill_cnt, uint8(31));
            spill_part = bitshift(code_val, int32(lo_shift));
            buf_hi     = spill_part;
            buf_lo     = uint32(0);
            bit_count  = spill_cnt;
        end
    end
end