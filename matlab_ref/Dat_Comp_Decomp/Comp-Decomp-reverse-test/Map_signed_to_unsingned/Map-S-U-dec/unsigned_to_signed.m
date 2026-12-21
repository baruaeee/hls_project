function e_out = unsigned_to_signed(u_in)
% UNSIGNED_TO_SIGNED Maps unsigned ZigZag integers back to signed
% prediction residuals for Golomb-Rice decoding.
%
% Inverse mapping rule:
%   u even  -->  e =  u / 2
%   u odd   -->  e = -(u + 1) / 2

u_val = double(u_in);

if mod(u_val, 2) == 0
    e_out = u_val / 2;
else
    e_out = -(u_val + 1) / 2;
end
end