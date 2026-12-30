e_ref = int16(load('residuals_data.txt'));
e_ref = e_ref(:);

e32 = int32(e_ref);
u_ref = zeros(size(e32), 'uint16');
non_neg = (e32 >= 0);
u_ref(non_neg)  = uint16(2 .* e32(non_neg));
u_ref(~non_neg) = uint16(-2 .* e32(~non_neg) - 1);

% Inline encode_golomb_rice_stream
u_hist  = uint16(4 * ones(1, 8));
win_sum = uint32(32);
bits    = uint8([]);
for i = 1:numel(u_ref)
    avg_u = bitshift(win_sum, -3);
    k = uint8(0);
    for b = 8:-1:0
        if bitget(avg_u, b + 1) ~= 0
            k = uint8(b);
            break;
        end
    end
    if k > uint8(8), k = uint8(8); end

    u_val = bitand(uint16(u_ref(i)), uint16(2047));
    q = bitshift(u_val, -int32(k));
    if q >= uint16(15)
        unary = [zeros(1, 15, 'uint8'), uint8(1)];
        esc   = uint8(bitget(uint32(u_val), 11:-1:1));
        bits  = [bits, unary, esc]; %#ok<AGROW>
    else
        unary = [zeros(1, double(q), 'uint8'), uint8(1)];
        if k > uint8(0)
            r = bitand(u_val, uint16(bitshift(uint32(1), int32(k)) - 1));
            rem_bits = uint8(bitget(uint32(r), double(k):-1:1));
        else
            rem_bits = uint8([]);
        end
        bits = [bits, unary, rem_bits]; %#ok<AGROW>
    end
    oldest  = u_hist(8);
    u_hist  = [u_val, u_hist(1:7)];
    win_sum = win_sum - uint32(oldest) + uint32(u_val);
end

% Inline pack_bits_to_axi32
rem_bits = mod(numel(bits), 32);
if rem_bits ~= 0
    bits = [bits, zeros(1, 32 - rem_bits, 'uint8')];
end
mat       = reshape(bits, 32, []).';
pow2      = uint32(2 .^ (31:-1:0));
words_ref = sum(uint32(mat) .* pow2, 2, 'native');

% Load file words if not already in workspace
txt = fileread('compressed_stream.txt');
toks = regexp(strtrim(txt), '0[xX][0-9a-fA-F]+|[0-9]+', 'match');
words = cellfun(@(t) uint32(sscanf(t(1 + 2*startsWith(t, {'0x','0X'}):end), ...
    '%x', 1)), toks(:));

rev_words = uint32(bin2dec(fliplr(dec2bin(words, 32))));
fprintf('word 1: file=0x%08X  rev=0x%08X  ref=0x%08X\n', ...
    words(1), rev_words(1), words_ref(1));
