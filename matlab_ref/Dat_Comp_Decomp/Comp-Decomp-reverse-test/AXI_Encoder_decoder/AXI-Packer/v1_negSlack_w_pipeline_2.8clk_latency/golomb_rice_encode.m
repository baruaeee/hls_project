function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE Two-word (32b + 32b) Golomb-Rice encoder & bit-packer.
% Eliminates the 64-bit barrel shifter for positive timing slack at II=1.

Q_MAX = uint32(15);

persistent cur_word next_word bit_count;

if isempty(cur_word) || reset
    cur_word  = uint32(0);
    next_word = uint32(0);
    bit_count = uint8(0);
end

q_val = uint32(q_in);
r_val = uint32(r_in);
k_val = uint8(k_in);
u_val = uint32(u_in);

% --- 1. Construct Bounded Codeword (Max 27 bits, fits in uint32) ---
if q_val < Q_MAX
    code_val = bitor(bitshift(uint32(1), k_val), r_val);
    code_len = uint8(q_val) + uint8(1) + k_val;
else
    code_val = bitor(uint32(2048), bitand(u_val, uint32(2047)));
    code_len = uint8(27);
end

% --- 2. Split Codeword Across Two 32-Bit Words (32-bit shifts only) ---
new_count = bit_count + code_len;

if new_count < uint8(32)
    % Entire codeword fits inside cur_word (no overflow into next_word)
    shift_left = uint8(32) - new_count;
    cur_word   = bitor(cur_word, bitshift(code_val, shift_left));
    bit_count  = new_count;

    if tlast_in
        tdata_out  = cur_word;
        tvalid_out = (bit_count > uint8(0));
        tlast_out  = true;
        cur_word   = uint32(0);
        next_word  = uint32(0);
        bit_count  = uint8(0);
    else
        tdata_out  = uint32(0);
        tvalid_out = false;
        tlast_out  = false;
    end
else
    % Codeword fills cur_word and spills (new_count - 32) bits into next_word
    spill_bits = new_count - uint8(32);
    upper_part = bitshift(code_val, -int8(spill_bits));
    lower_part = bitshift(code_val, uint8(32) - spill_bits);

    tdata_out  = bitor(cur_word, upper_part);
    tvalid_out = true;

    % Promote spillover bits to cur_word for next clock cycle
    cur_word   = lower_part;
    next_word  = uint32(0);
    bit_count  = spill_bits;
    tlast_out  = tlast_in && (bit_count == uint8(0));
end
end