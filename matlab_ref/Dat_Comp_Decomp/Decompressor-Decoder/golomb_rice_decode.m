function [q_out, r_out, u_out, is_escape_out, sym_valid_out] = golomb_rice_decode( ...
    tdata_in, tvalid_in, tlast_in, k_in, reset)
% GOLOMB_RICE_DECODE Unpacks MSB-aligned 32-bit Golomb-Rice AXI-Stream words.
% Inputs:
%   tdata_in      : 32-bit compressed word (uint32)
%   tvalid_in     : High when tdata_in is valid (logical)
%   tlast_in      : End-of-frame flag on input word (logical)
%   k_in          : Current Rice parameter k in [0..8] (uint8)
%   reset         : Synchronous reset (logical)
% Outputs:
%   q_out         : Decoded quotient (uint8)
%   r_out         : Decoded remainder for normal mode (uint8)
%   u_out         : Decoded 11-bit escape value when q == 15 (uint16)
%   is_escape_out : True when an escape codeword (q == 15) was decoded (logical)
%   sym_valid_out : True when a complete symbol is emitted on this call (logical)

    Q_MAX = uint8(15);

    % Persistent shift buffer holding up to 64 bits (MSB-aligned in uint64)
    persistent shift_reg avail_bits frame_ended;

    if isempty(shift_reg) || reset
        shift_reg   = uint64(0);
        avail_bits  = uint8(0);
        frame_ended = false;
    end

    q_out         = uint8(0);
    r_out         = uint8(0);
    u_out         = uint16(0);
    is_escape_out = false;
    sym_valid_out = false;

    if frame_ended && ~tvalid_in
        return;
    end

    if reset && ~tvalid_in
        frame_ended = false;
        return;
    end

    k_val = uint8(bitand(k_in, uint8(15)));

    % 1. Shift incoming 32-bit word into MSB position of 64-bit buffer
    % Top of tdata_in (bit 31) should land at bit (63 - avail_bits) of shift_reg,
    % which is a shift of (32 - avail_bits) from bit 31 -> bit 63:
    % Since uint64(tdata_in) starts at bits 31..0, moving bit 31 to bit (63 - avail_bits)
    % is a left shift by (32 - avail_bits):
    if tvalid_in
        shift_amt = int32(32) - int32(avail_bits);
        shift_reg = bitor(shift_reg, bitshift(uint64(uint32(tdata_in)), shift_amt));
        avail_bits = avail_bits + uint8(32);
        if tlast_in
            frame_ended = true;
        end
    end

    % Need at least (Q_MAX + 1) = 16 bits to inspect unary prefix + stop bit
    if avail_bits < uint8(16)
        return;
    end

    % 2. Count leading zeros in top 16 bits (bits 63..48 of shift_reg)
    top16 = uint16(bitshift(shift_reg, -48));
    q_cnt = uint8(0);
    found_one = false;

    for idx = uint8(0):Q_MAX
        bit_mask = bitshift(uint16(32768), -int32(idx)); % 0x8000 >> idx
        if bitand(top16, bit_mask) ~= uint16(0)
            q_cnt = idx;
            found_one = true;
            break;
        end
    end

    % If no '1' stop bit appeared in the first 16 bits, stream is padded/ended
    if ~found_one
        return;
    end

    if q_cnt < Q_MAX
        % Normal mode: q_cnt zeros + 1 stop bit + k_val remainder bits
        needed_bits = q_cnt + uint8(1) + k_val;
        if avail_bits < needed_bits
            return;
        end

        rem_val = uint8(0);
        if k_val > uint8(0)
            rem_shift = int32(64) - int32(q_cnt) - int32(1) - int32(k_val);
            rem_mask  = bitshift(uint64(1), uint32(k_val)) - uint64(1);
            rem_val   = uint8(bitand(bitshift(shift_reg, rem_shift), rem_mask));
        end

        % Consume needed_bits from MSB
        shift_reg  = bitshift(shift_reg, int32(needed_bits));
        avail_bits = avail_bits - needed_bits;

        q_out         = q_cnt;
        r_out         = rem_val;
        u_out         = uint16(0);
        is_escape_out = false;
        sym_valid_out = true;
    else
        % Escape mode: 15 zeros + 1 stop bit + 11-bit raw u (total 27 bits)
        needed_bits = uint8(27);
        if avail_bits < needed_bits
            return;
        end

        u_shift = int32(64) - int32(27); % 37
        u_raw   = uint16(bitand(bitshift(shift_reg, u_shift), uint64(2047)));

        shift_reg  = bitshift(shift_reg, int32(needed_bits));
        avail_bits = avail_bits - needed_bits;

        q_out         = Q_MAX;
        r_out         = uint8(0);
        u_out         = u_raw;
        is_escape_out = true;
        sym_valid_out = true;
    end
end