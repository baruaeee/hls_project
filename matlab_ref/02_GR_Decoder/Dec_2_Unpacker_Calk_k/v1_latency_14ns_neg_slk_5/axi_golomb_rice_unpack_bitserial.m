function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_in, reset)
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent bit_buf avail_bits last_flag
persistent state q_cnt r_shift bit_idx k_latch
persistent shift_amount_reg

S_Q     = uint8(0);
S_R     = uint8(1);
S_ESC   = uint8(2);
S_KWAIT = uint8(3);

if isempty(bit_buf) || logical(reset)
    bit_buf          = uint64(0);
    avail_bits       = uint8(0);
    last_flag        = false;
    state            = S_Q;
    q_cnt            = uint8(0);
    r_shift          = uint16(0);
    bit_idx          = uint8(0);
    k_latch          = uint8(0);
    shift_amount_reg = uint8(32);   % 32 - 0
end

% ---- REFILL FIRST (independent of FSM state) ----
refill_en = logical(tvalid_in) && (avail_bits <= uint8(32)) && (~last_flag);
tready_out = refill_en || last_flag;  % or keep original tready semantics

buf_with_word   = bit_buf;
avail_with_word = avail_bits;
last_next       = last_flag;

if refill_en
    % shift_amount_reg is REGISTERED → shifter starts at cycle start
    word_shifted    = bitshift(uint64(uint32(tdata_in)), int32(shift_amount_reg));
    buf_with_word   = bitor(bit_buf, word_shifted);
    avail_with_word = avail_bits + uint8(32);
    if logical(tlast_in)
        last_next = true;
    end
end

% ---- FSM: consume one bit from buf_with_word (if not KWAIT) ----
buf_n   = buf_with_word;
avail_n = avail_with_word;
state_n = state;
q_n     = q_cnt;
r_n     = r_shift;
idx_n   = bit_idx;
k_n     = k_latch;
u_n     = uint16(0);
vld_n   = false;

consume_en = (avail_with_word > uint8(0)) && (state ~= S_KWAIT);

if consume_en
    cur_bit = bitand(bitshift(buf_with_word, -int32(63)), uint64(1));
    buf_n   = bitshift(buf_with_word, 1);
    avail_n = avail_with_word - uint8(1);

    if state == S_Q
        if cur_bit == uint64(0)
            q_n = q_cnt + uint8(1);
            if q_n > uint8(15), q_n = uint8(15); end
        else
            if q_cnt >= uint8(15)
                state_n = S_ESC;
                idx_n   = uint8(0);
                r_n     = uint16(0);
            else
                k_n     = bitand(uint8(k_in), uint8(15));
                state_n = S_R;
                idx_n   = uint8(0);
                r_n     = uint16(0);
            end
        end
    elseif state == S_R
        r_n = bitor(bitshift(r_shift, 1), uint16(cur_bit));
        if bit_idx + uint8(1) >= k_latch
            u_n     = bitor(bitshift(uint16(q_cnt), int32(k_latch)), r_n);
            vld_n   = true;
            q_n     = uint8(0);
            state_n = S_KWAIT;
        else
            idx_n = bit_idx + uint8(1);
        end
    elseif state == S_ESC
        r_n = bitor(bitshift(r_shift, 1), uint16(cur_bit));
        if bit_idx + uint8(1) >= uint8(11)
            u_n     = r_n;
            vld_n   = true;
            q_n     = uint8(0);
            state_n = S_KWAIT;
        else
            idx_n = bit_idx + uint8(1);
        end
    end
elseif state == S_KWAIT
    state_n = S_Q;
end

% ---- Commit ----
bit_buf    = buf_n;
avail_bits = avail_n;
last_flag  = last_next;
state      = state_n;
q_cnt      = q_n;
r_shift    = r_n;
bit_idx    = idx_n;
k_latch    = k_n;

% ---- Pre-compute NEXT cycle's shift amount ----
shift_amount_reg = uint8(32) - avail_n;

u_rec     = u_n;
u_valid   = vld_n;
saw_tlast = last_flag;
end