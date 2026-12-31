function u_out = signed_to_unsigned(e_in)
% SIGNED_TO_UNSIGNED Vectorized ZigZag mapping for Golomb-Rice coding.
%   e >= 0  -->  2 * e
%   e <  0  --> -2 * e - 1

e32 = int32(e_in);
u32 = zeros(size(e32), 'uint32');

non_neg = (e32 >= 0);
u32(non_neg)  = uint32(2) .* uint32(e32(non_neg));
u32(~non_neg) = uint32(-2 .* e32(~non_neg) - 1);

% Clamp to uint16 if your downstream packer/decoder expects 16-bit unsigned
u_out = uint16(min(u32, uint32(intmax('uint16'))));
end
