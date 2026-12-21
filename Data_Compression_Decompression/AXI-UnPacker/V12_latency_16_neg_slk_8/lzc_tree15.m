function [found, idx] = lzc_tree15(bits15)
coder.inline('always');
% Balanced 15-bit leading-one detector (index 0 = MSB bits15(1), 14 = bits15(15))
b = logical(bits15(:)');
if numel(b) < 15
    b(15) = false;
end

% Level 1: pairs (7 pairs + 1 singleton)
v1 = false(1, 8);
i1 = zeros(1, 8, 'uint8');
for p = 0:6
    hi = b(2*p + 1);
    lo = b(2*p + 2);
    v1(p + 1) = hi || lo;
    if hi
        i1(p + 1) = uint8(2*p);
    else
        i1(p + 1) = uint8(2*p + 1);
    end
end
v1(8) = b(15);
i1(8) = uint8(14);

% Level 2: 4 groups
v2 = false(1, 4);
i2 = zeros(1, 4, 'uint8');
for p = 0:3
    if v1(2*p + 1)
        v2(p + 1) = true;
        i2(p + 1) = i1(2*p + 1);
    else
        v2(p + 1) = v1(2*p + 2);
        i2(p + 1) = i1(2*p + 2);
    end
end

% Level 3: 2 groups
v3 = false(1, 2);
i3 = zeros(1, 2, 'uint8');
for p = 0:1
    if v2(2*p + 1)
        v3(p + 1) = true;
        i3(p + 1) = i2(2*p + 1);
    else
        v3(p + 1) = v2(2*p + 2);
        i3(p + 1) = i2(2*p + 2);
    end
end

% Level 4: final root
if v3(1)
    found = true;
    idx   = i3(1);
elseif v3(2)
    found = true;
    idx   = i3(2);
else
    found = false;
    idx   = uint8(15);
end
end
