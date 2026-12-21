function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_fast(tdata_in, tvalid_in, tlast_in, k_in, reset)
% Decoupled-reservoir Golomb-Rice unpacker with clean D1->D2 valid/k
% pipeline registers and single-shot consume handshake.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent res_buf res_bits last_latched
persistent d1_win d1_avail d1_q d1_found d1_k d1_valid
persistent out_u out_vld pending_consume pending_cons_vld

if isempty(res_buf) || logical(reset)
    res_buf          = uint64(0);
    res_bits         = uint8(0);
    last_latched     = false;
    d1_win           = uint32(0);
    d1_avail         = uint8(0);
    d1_q             = uint8(0);
    d1_found         = false;
    d1_k             = uint8(0);
    d1_valid         = false;
    out_u            = uint32(0);
    out_vld          = false;
    pending_consume  = uint8(0);
    pending_cons_vld = false;
end

% --- 1. Reservoir state update (consume previous decode + optional AXI push) ---
buf_w  = res_buf;
bits_w = res_bits;
last_w = last_latched;

consumed_now = false;
if pending_cons_vld
    c = pending_consume;
    if (c > uint8(0)) && (c <= bits_w)
        buf_w        = bitshift(buf_w, int32(c));
        bits_w       = bits_w - c;
        consumed_now = true;
    end
end

can_push   = (bits_w <= uint8(32)) && (~last_w);
tready_out = can_push;

pushed_now = false;
if logical(tvalid_in) && can_push
    shift_r    = uint8(32) - bits_w; % 0..32
    word64     = bitshift(uint64(uint32(tdata_in)), int32(shift_r));
    buf_w      = bitor(buf_w, word64);
    bits_w     = bits_w + uint8(32);
    pushed_now = true;
    if logical(tlast_in)
        last_w = true;
    end
end

% --- 2. Stage D2: single-shot extraction from D1 ---
next_u      = uint32(0);
next_vld    = false;
next_cons   = uint8(0);
next_cons_v = false;
d2_consumed = false;

if d1_valid
    k_d2 = bitand(d1_k, uint8(15));
    if d1_found
        req_bits = d1_q + uint8(1) + k_d2;
        if (req_bits <= uint8(32)) && (d1_avail >= req_bits)
            rem_val = uint16(0);
            if k_d2 > uint8(0)
                sh_r    = int32(32) - int32(req_bits);
                mask_k  = bitshift(uint32(1), int32(k_d2)) - uint32(1);
                rem_val = uint16(bitand(bitshift(d1_win, -sh_r), mask_k));
            end
            next_u      = bitor(bitshift(uint32(d1_q), int32(k_d2)), uint32(rem_val));
            next_vld    = true;
            next_cons   = req_bits;
            next_cons_v = true;
            d2_consumed = true;
        end
    elseif d1_avail >= uint8(27)
        stop_bit = bitand(bitshift(d1_win, int32(-16)), uint32(1));
        if stop_bit == uint32(1)
            raw_11      = bitand(bitshift(d1_win, int32(-5)), uint32(2047));
            next_u      = uint32(raw_11);
            next_vld    = true;
            next_cons   = uint8(27);
            next_cons_v = true;
            d2_consumed = true;
        end
    end
end

% --- 3. Stage D1: scan reservoir top window ---
win_now   = uint32(bitshift(buf_w, -32));
avail_now = bits_w;

bits15 = false(1, 15);
for i = 0:14
    m = bitshift(uint32(1), uint32(31 - i));
    bits15(i + 1) = (bitand(win_now, m) ~= uint32(0));
end
[found_now, q_now] = lzc_tree15(bits15);

% Only load a new D1 entry when D2 is not holding a pending consume and
% either D1 was just consumed, empty, or the reservoir gained new bits.
can_load_d1 = (~pending_cons_vld) && (~next_cons_v) && ...
              (avail_now > uint8(0)) && ...
              (d2_consumed || consumed_now || pushed_now || (~d1_valid));

% --- 4. Outputs & state commit ---
u_rec     = out_u;
u_valid   = out_vld;
saw_tlast = last_w;

res_buf      = buf_w;
res_bits     = bits_w;
last_latched = last_w;

if can_load_d1
    d1_win   = win_now;
    d1_avail = avail_now;
    d1_q     = q_now;
    d1_found = found_now;
    d1_k     = bitand(uint8(k_in), uint8(15));
    d1_valid = true;
elseif d2_consumed || consumed_now
    d1_valid = false;
end

out_u            = next_u;
out_vld          = next_vld;
pending_consume  = next_cons;
pending_cons_vld = next_cons_v;
end
