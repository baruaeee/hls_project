function e_out = unsigned_to_signed(u_in)
%#codegen
u16  = bitand(uint16(u_in), uint16(2047));
lsb  = bitand(u16, uint16(1));
half = bitshift(u16, -1);
mask = int16(0) - int16(lsb);
e_out = bitxor(int16(half), mask);
end