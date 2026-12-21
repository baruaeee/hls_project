function [tdata_out, tvalid_out, tlast_out] = golomb_rice_encode(q_in, r_in, k_in, u_in, tlast_in, reset)
% GOLOMB_RICE_ENCODE Zero-loss tlast flush at II = 1, Latency = 2 (D = 3)
% with direct state updates and full 32-bit spill preservation.

Q_MAX = uint8(15);

persistent buf_hi bit_count flush_pending flush_word;

if isempty(buf_hi) || reset
    buf_hi        = uint32(0);
    bit_count     = uint8(0);
    flush_pending = false;
    flush_word    = uint32(0);
end

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

q_val = uint8(q_in);
r_val = uint8(r_in);
k_val = uint8(k_in);
u_val = uint16(u_in);

% 1. Codeword & length
if q_val < Q_MAX
    k_shift  = bitand(k_val, uint8(15));
    code_val = bitor(bitshift(uint32(1), uint32(k_shift)), uint32(r_val));
    code_len = q_val + uint8(1) + k_shift;
else
    code_val = bitor(uint32(2048), uint32(bitand(u_val, uint16(2047))));
    code_len = uint8(27);
end

% 2. Parallel shift candidates
total_bits = bit_count + code_len;

rem_space  = bitand(uint8(32) - total_bits, uint8(31));
hi_fit_shl = bitshift(code_val, uint32(rem_space));

spill_cnt  = bitand(total_bits - uint8(32), uint8(31));
hi_ovf_shr = bitshift(code_val, -int32(spill_cnt));
lo_ovf_shl = bitshift(code_val, int32(bitand(uint8(32) - spill_cnt, uint8(31))));

% 3. Stream packing & zero-loss flush (direct state updates)
tdata_out  = uint32(0);
tvalid_out = false;
tlast_out  = false;

if flush_pending
    tdata_out     = flush_word;
    tvalid_out    = true;
    tlast_out     = true;
    buf_hi        = uint32(0);
    bit_count     = uint8(0);
    flush_pending = false;
    flush_word    = uint32(0);

elseif total_bits < uint8(32)
    hi_merged = bitor(buf_hi, hi_fit_shl);
    if tlast_in
        tdata_out  = hi_merged;
        tvalid_out = (total_bits > uint8(0));
        tlast_out  = true;
        buf_hi     = uint32(0);
        bit_count  = uint8(0);
    else
        buf_hi     = hi_merged;
        bit_count  = total_bits;
    end

elseif total_bits == uint8(32)
    tdata_out  = bitor(buf_hi, code_val);
    tvalid_out = true;
    tlast_out  = tlast_in;
    buf_hi     = uint32(0);
    bit_count  = uint8(0);

else
    % total_bits > 32
    tdata_out  = bitor(buf_hi, hi_ovf_shr);
    tvalid_out = true;
    buf_hi     = uint32(0);
    bit_count  = uint8(0);

    if tlast_in
        flush_pending = true;
        flush_word    = lo_ovf_shl;
    else
        buf_hi        = lo_ovf_shl;
        bit_count     = spill_cnt;
    end
end
end