function e_out = unsigned_to_signed(u_in)
%#codegen
u16  = bitand(uint16(u_in), uint16(2047));
half = int16(bitshift(u16, -1));
if bitand(u16, uint16(1)) == uint16(0)
    e_out = half;
else
    e_out = -(half + int16(1));
end
end