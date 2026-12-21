function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE Zero-loss tlast flush at II = 1, Latency = 2 (D = 3)
% with parallelized bit-shift paths and full 32-bit spill preservation.
% GOLOMB_RICE_ENCODE Zero-loss tlast flush at II = 1, Latency = 1 (D = 2)
% with parallelized bit-shift paths and lean state registers.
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

    Q_MAX = uint8(15);  % Escape threshold (caps unary length at 15 zeros)

    % tells the function to remember the values of those variables between
    % consecutive function calls instead of erasing them when the function returns.
    persistent buf_hi bit_count flush_pending flush_word;

    % When MATLAB first declares persistent buf_hi, bit_count, etc;, MATLAB
    % automatically initializes them to an empty array ([]) before the first function call.
    % if the array is empty or reset triggered it defines the data type
    if isempty(buf_hi) || reset
        buf_hi        = uint32(0);
        bit_count     = uint8(0);
        flush_pending = false;
        flush_word    = uint32(0);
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
    q_val = uint8(q_in);    % adjust bit number based in input data stream size
    r_val = uint8(r_in);
    k_val = uint8(k_in);
    u_val = uint16(u_in);

    % 1. Codeword & length (independent of bit_count)
    if q_val < Q_MAX    % Checks whether the quotient fits within the standard Golomb-Rice range
        % Normal Mode: [q zeros] [1 stop bit] [k-bit remainder r]
        % Numeric value is simply: (1 << k) | r
        % bit masking k_shift to keep it small (4 bits), simpler/narrow shift-amount range
        % so it synthesizes a clean barrel/shift path without wide shift width logic.
        k_shift  = bitand(k_val, uint8(15));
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
        code_val = bitor(bitshift(uint32(1), uint32(k_shift)), uint32(r_val));
        code_len = q_val + uint8(1) + k_shift;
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
        code_len = uint8(27);   % 5 bit is enough
    end

    % 2. Compute total_bits and parallel shift candidates early
    total_bits = bit_count + code_len;

    % Candidate for total_bits < 32: shift left by (32 - total_bits)
    % represents how many bits of the 32-bit output word would be occupied after adding this codeword.
    % masks the shift amount to 5 bits (0..31), giving HDL / HLS a bounded shift width
    % so it synthesizes clean shift hardware instead of wide shift control.
    rem_space  = bitand(uint8(32) - total_bits, uint8(31));
    % Shifts code_val left by rem_space bits (uint32 shift amount is positive
    % in MATLAB's bitshift, meaning a logical left shift).
    % Why It Is Computed Before the if/else Branch Computing hi_fit_shl unconditionally
    % alongside the overflow shift candidates lets the synthesizer evaluate the shifter
    % in parallel with branch/comparison logic rather than gating the shift operation behind
    % a conditional branch—helping keep II = 1 and timing clean on the 10.00 ns target.
    hi_fit_shl = bitshift(code_val, uint32(rem_space));

    % Candidate for total_bits > 32: spill_cnt = total_bits - 32
    % When total_bits > 32, total_bits - 32 is the exact number of bits of the current
    % codeword that do not fit into the active 32-bit word. Masking with uint8(31) bounds
    % the shift width to 5 bits (0..31) so HDL Coder / Vitis HLS synthesizes
    % a clean fixed-width barrel/shift path.
    spill_cnt  = bitand(total_bits - uint8(32), uint8(31));
    % A negative shift count in MATLAB's bitshift performs a logical right shift (lshr on unsigned uint32).
    % Shifting code_val right by spill_cnt drops the spill_cnt LSBs that won't fit in the current word
    % and aligns the surviving MSBs (code_len - spill_cnt bits) into the exact low-order bit positions
    % remaining at the bottom of the current 32-bit word so bitor(buf_hi, hi_ovf_shr) completes the word cleanly.
    hi_ovf_shr = bitshift(code_val, -int32(spill_cnt));
    % A positive shift count shifts code_val left by 32 - spill_cnt bits (masked to 0..31),
    % positioning the spill_cnt overflowing LSBs up toward the MSB end of a 32-bit word for the
    % next cycle's accumulation (next_buf_hi when continuing, or flush_word when tlast_in ends the frame).
    lo_ovf_shl = bitshift(code_val, int32(bitand(uint8(32) - spill_cnt, uint8(31))));

    % Default outputs & next-state values
    tdata_out          = uint32(0);
    tvalid_out         = false;
    tlast_out          = false;
    % Preserves the current accumulated 32-bit word buffer and bit count by default,
    % so individual branches only need to overwrite them when bits are consumed, flushed, or updated.
    next_buf_hi        = buf_hi;
    next_bit_count     = bit_count;
    % Clears the pending frame-end flush flag and flush word by default so flush_pending
    % only stays high on the single follow-up cycle where a tlast_in spill word must be emitted.
    next_flush_pending = false;
    next_flush_word    = uint32(0);

    % Checks the 1-bit state flag raised on the previous cycle when tlast_in arrived alongside
    % an overflow (total_bits > 32). Because this sits at the very top of the if/elseif chain,
    % draining the tail word takes top priority over new incoming packing logic.
    if flush_pending
        % Outputs the 32-bit word holding the MSB-aligned leftover
        % bits (lo_ovf_shl) captured during the overflow cycle.
        tdata_out          = flush_word;
        tvalid_out         = true;
        tlast_out          = true;
        next_buf_hi        = uint32(0);
        next_bit_count     = uint8(0);
        next_flush_pending = false;
        next_flush_word    = uint32(0);

    elseif total_bits < uint8(32)
        hi_merged = bitor(buf_hi, hi_fit_shl);
        if tlast_in
            tdata_out      = hi_merged;
            tvalid_out     = (total_bits > uint8(0));
            tlast_out      = true;
            next_buf_hi    = uint32(0);
            next_bit_count = uint8(0);
        else
            next_buf_hi    = hi_merged;
            next_bit_count = total_bits;
        end

    elseif total_bits == uint8(32)
        tdata_out      = bitor(buf_hi, code_val);
        tvalid_out     = true;
        tlast_out      = tlast_in;
        next_buf_hi    = uint32(0);
        next_bit_count = uint8(0);

    else
        % total_bits > 32
        tdata_out  = bitor(buf_hi, hi_ovf_shr);
        tvalid_out = true;

        if tlast_in
            tlast_out          = false;
            next_buf_hi        = uint32(0);
            next_bit_count     = uint8(0);
            next_flush_pending = true;
            next_flush_word    = lo_ovf_shl;
        else
            tlast_out      = false;
            next_buf_hi    = lo_ovf_shl;
            next_bit_count = spill_cnt;
        end
    end

    buf_hi        = next_buf_hi;
    bit_count     = next_bit_count;
    flush_pending = next_flush_pending;
    flush_word    = next_flush_word;
end