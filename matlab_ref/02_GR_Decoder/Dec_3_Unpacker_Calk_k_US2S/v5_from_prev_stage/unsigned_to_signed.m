function e_out = unsigned_to_signed(u_in)
%#codegen
% Branchless ZigZag inverse: e = (u >> 1) ^ -(u & 1)
% Bit-exact with the even/odd rule, verified for all u in [0, 2047].
% No double, no mod/divider, no branch -> ~1.5 ns of LUT-level logic.
u_val  = bitand(uint16(u_in), uint16(2047));
lsb_i  = int16(bitand(u_val, uint16(1)));
mask_i = int16(0) - lsb_i;          % 0 (even) or -1 (= 0xFFFF, odd)
half_i = int16(bitshift(u_val, -1));
e_out  = bitxor(half_i, mask_i);
end