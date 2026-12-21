function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_pipe(tdata_in, tvalid_in, tlast_in, k_in, reset)
% AXI Golomb-Rice unpacker, PIPELINED + timing-optimized (Option 2, rev 2).
%
% Structure (one clock per stage boundary):
%   S1 (registered) : reservoir, shift-by-consume + AXI accept
%   S2+S3 (comb)    : CLZ + decode on the post-consume / PRE-accept window
%   S4 (registered) : u_rec / u_valid / consume  (== block outputs)
%
% Timing fixes vs rev 1 (applied after Vitis HLS reported 22.1 ns state delay):
%   1. max_scan masking of bits15 REMOVED. A '1' below avail is a stale bit,
%      but its decode always fails the downstream avail>=req / avail>=27
%      checks (req = idx+1+k > avail when idx >= avail), and the escape path
%      is gated by avail>=27 > 15. This deletes a cmp + select + 15 AND gates
%      from the front of the critical path (~4.7 ns).
%   2. Consume shift is UNCONDITIONAL. cons_n == 0 whenever vld_n == 0, and
%      shift-by-0 is the identity (x<<0 | x>>32 = x, x-0 = x), so the
%      apply-mux (cmp + xor + 2xand + 3 selects) is deleted (~4 ns).
%   3. req adder split: k1 = k+1 (input-side, off critical path);
%      req = q_cnt + k1 (single 5-bit fabric add instead of 3.4 ns ternary).
%
% Same port list as axi_golomb_rice_unpack_v2 -> drop-in replacement.
% Throughput: 1 sample/cycle. Latency: u_valid is 1 cycle after the decode
% decision (total ~2-3 cycles from tdata acceptance to u_valid).
%
% IMPORTANT (k sideband): the TB must drive k_in for the sample being
% DECODED, which runs one sample ahead of u_valid (TB:
% k_curr = k_ref(dec_idx + u_valid_prev + 1)). tdata/tvalid/tlast/tready
% handshake is unchanged. Requires lzc_tree15.m (unchanged).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent buf_hi buf_lo avail_bits stream_done
persistent s3_u s3_vld s3_consume

if isempty(buf_hi) || reset
    buf_hi = uint32(0); buf_lo = uint32(0);
    avail_bits = uint8(0); stream_done = false;
    s3_u = uint16(0); s3_vld = false; s3_consume = uint8(0);
end

w_hi  = buf_hi;
w_lo  = buf_lo;
w_avail = avail_bits;

% ============ S1a: consume shift (UNCONDITIONAL; c==0 -> identity) =======
c  = s3_consume;                 % 0..27; guaranteed 0 when s3_vld == false
ci = int32(c);
carry = bitshift(w_lo, -(32 - ci));   % shift by -32 when c==0 -> uint32(0)
w_hi  = bitor(bitshift(w_hi, ci), carry);
w_lo  = bitshift(w_lo, ci);
w_avail = w_avail - c;

% ===== S2+S3 (comb): decode PRE-accept window, NO max_scan masking =======
bits15 = false(1, 15);
for i = 0:14
    mask = bitshift(uint32(1), uint32(31 - i));   % constant per unrolled i
    bits15(i + 1) = (bitand(w_hi, mask) ~= uint32(0));
end
[found, idx] = lzc_tree15(bits15);
if found
    q_cnt = uint8(idx);
else
    q_cnt = uint8(15);           % escape candidate; avail>=27 gate decides
end
k_val = bitand(uint8(k_in), uint8(15));
k1    = k_val + uint8(1);        % input-side add (off critical path)

u_n     = uint16(0);
vld_n   = false;
cons_n  = uint8(0);

if q_cnt == uint8(15)
    % ---- escape: stop bit at w_hi[16], 11-bit payload at w_hi[15:5] ----
    if w_avail >= uint8(27)
        stop_bit = bitand(bitshift(w_hi, -int32(16)), uint32(1));
        if stop_bit == uint32(1)
            u_n    = uint16(bitand(bitshift(w_hi, -int32(5)), uint32(2047)));
            vld_n  = true;
            cons_n = uint8(27);
        end
    end
elseif found
    % ---- normal codeword: q zeros, stop 1, k-bit remainder ----
    req = q_cnt + k1;
    if w_avail >= req
        rem_val = uint8(0);
        if k_val > uint8(0)
            mask_k = bitshift(uint32(1), uint32(k_val)) - uint32(1);
            rem_val = uint8(bitand(bitshift(w_hi, -int32(32 - int32(req))), mask_k));
        end
        u_n    = uint16(bitor(bitshift(uint16(q_cnt), int32(k_val)), uint16(rem_val)));
        vld_n  = true;
        cons_n = req;
    end
end

% ============ S1b: AXI accept (post-consume, allows straddle) ============
w_done = stream_done;
tready_out = (~w_done) && (w_avail <= uint8(32));
if logical(tvalid_in) && tready_out
    if w_avail == uint8(0)
        w_hi = bitor(w_hi, uint32(tdata_in));
    elseif w_avail == uint8(32)
        w_lo = bitor(w_lo, uint32(tdata_in));
    else
        free_hi = uint8(32) - w_avail;
        hi_part = bitshift(uint32(tdata_in), -int32(w_avail));
        lo_part = bitshift(uint32(tdata_in), int32(free_hi));
        w_hi = bitor(w_hi, hi_part);
        w_lo = bitor(w_lo, lo_part);
    end
    w_avail = w_avail + uint8(32);
    if logical(tlast_in)
        w_done = true;
    end
end

% ============ S4: outputs are the S3 registers ============
u_rec     = s3_u;
u_valid   = s3_vld;
saw_tlast = stream_done;

% ============ commit ============
buf_hi    = w_hi;
buf_lo    = w_lo;
avail_bits = w_avail;
stream_done = w_done;
s3_u      = u_n;
s3_vld    = vld_n;
s3_consume = cons_n;
end