function [u_rec, u_valid, tready_out, saw_tlast, k_used] = ...
    axi_golomb_rice_unpack_with_k(tdata_in, tvalid_in, tlast_in, reset)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent k_reg u_reg_prev u_vld_reg_prev
persistent buf_hi avail_bits last_flag
persistent state q_cnt r_shift bit_idx k_latch

S_Q     = uint8(0);
S_R     = uint8(1);
S_ESC   = uint8(2);
S_KWAIT = uint8(3);

if isempty(k_reg) || logical(reset)
    k_reg          = uint8(2);
    u_reg_prev     = uint16(0);
    u_vld_reg_prev = false;
    buf_hi         = uint32(0);
    avail_bits     = uint8(0);
    last_flag      = false;
    state          = S_Q;
    q_cnt          = uint8(0);
    r_shift        = uint16(0);
    bit_idx        = uint8(0);
    k_latch        = uint8(0);
end

w_hi    = buf_hi;
w_avail = avail_bits;
w_last  = last_flag;
w_state = state;
w_q     = q_cnt;
w_r     = r_shift;
w_idx   = bit_idx;
w_k     = k_latch;
w_u     = uint16(0);
w_vld   = false;

% ---- Refill ONLY at avail_bits == 0 (32-bit buffer, no straddle) ----
refill_en  = logical(tvalid_in) && (avail_bits == uint8(0)) && (~last_flag);
tready_out = refill_en || last_flag;

if refill_en
    w_hi    = uint32(tdata_in);
    w_avail = uint8(32);
    if logical(tlast_in)
        w_last = true;
    end
end

% ---- Consume decision ----
avail_nz        = (w_avail > uint8(0));
state_not_kwait = (state ~= S_KWAIT);
consume_en      = avail_nz && state_not_kwait;

% ---- Precompute q << k for k = 0..8 (16-bit constants force 16-bit result) ----
q_u16 = uint16(q_cnt);
q_sh  = uint16(0);
if k_latch == uint8(0)
    q_sh = q_u16;
elseif k_latch == uint8(1)
    q_sh = q_u16 * uint16(2);
elseif k_latch == uint8(2)
    q_sh = q_u16 * uint16(4);
elseif k_latch == uint8(3)
    q_sh = q_u16 * uint16(8);
elseif k_latch == uint8(4)
    q_sh = q_u16 * uint16(16);
elseif k_latch == uint8(5)
    q_sh = q_u16 * uint16(32);
elseif k_latch == uint8(6)
    q_sh = q_u16 * uint16(64);
elseif k_latch == uint8(7)
    q_sh = q_u16 * uint16(128);
else
    q_sh = q_u16 * uint16(256);
end

% ---- FSM: consume one bit (not in KWAIT) ----
if consume_en
    cur_bit = bitand(bitshift(w_hi, -int32(31)), uint32(1));
    w_hi    = bitshift(w_hi, 1);   % fixed shift by 1 — wires, 0 ns
    w_avail = w_avail - uint8(1);

    if state == S_Q
        if cur_bit == uint32(0)
            w_q = q_cnt + uint8(1);
            if w_q > uint8(15), w_q = uint8(15); end
        else
            if q_cnt >= uint8(15)
                w_state = S_ESC;
                w_idx   = uint8(0);
                w_r     = uint16(0);
            else
                w_k     = k_reg;
                w_state = S_R;
                w_idx   = uint8(0);
                w_r     = uint16(0);
            end
        end
    elseif state == S_R
        w_r = bitor(bitshift(r_shift, 1), uint16(cur_bit));
        if (bit_idx + uint8(1)) >= k_latch
            w_u     = bitor(q_sh, w_r);
            w_vld   = true;
            w_q     = uint8(0);
            w_state = S_KWAIT;
        else
            w_idx = bit_idx + uint8(1);
        end
    elseif state == S_ESC
        w_r = bitor(bitshift(r_shift, 1), uint16(cur_bit));
        if (bit_idx + uint8(1)) >= uint8(11)
            w_u     = w_r;
            w_vld   = true;
            w_q     = uint8(0);
            w_state = S_KWAIT;
        else
            w_idx = bit_idx + uint8(1);
        end
    end
elseif state == S_KWAIT
    w_state = S_Q;
end

% ---- Commit ----
buf_hi     = w_hi;
avail_bits = w_avail;
last_flag  = w_last;
state      = w_state;
q_cnt      = w_q;
r_shift    = w_r;
bit_idx    = w_idx;
k_latch    = w_k;

% ---- calc_rice_k_dec on PREVIOUS u_reg_prev ----
if u_vld_reg_prev
    k_next = calc_rice_k_dec(u_reg_prev, reset);
    k_reg  = uint8(k_next);
end

% ---- Register current u for next cycle ----
u_reg_prev     = w_u;
u_vld_reg_prev = w_vld;

% ---- Outputs ----
u_rec     = w_u;
u_valid   = w_vld;
saw_tlast = last_flag;
k_used    = k_reg;
end