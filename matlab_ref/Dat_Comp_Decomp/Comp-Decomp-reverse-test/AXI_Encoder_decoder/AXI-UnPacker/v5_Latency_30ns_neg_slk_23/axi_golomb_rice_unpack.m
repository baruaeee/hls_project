function [q_out, r_out, u_esc_out, is_escape_out, valid_out, last_out, tready_out] = ...
    axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, k_in, reset)
% AXI_GOLOMB_RICE_UNPACK Unpacks 32-bit AXI-Stream Golomb-Rice words using
% two 32-bit buffers (buf_hi, buf_lo) and a loop-free leading-zero detector.

    Q_MAX = uint8(15);

    persistent buf_hi buf_lo bit_cnt saw_tlast;

    if isempty(buf_hi) || reset
        buf_hi    = uint32(0);
        buf_lo    = uint32(0);
        bit_cnt   = uint8(0);
        saw_tlast = false;
    end

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    data_u32 = uint32(tdata_in);
    valid_in = logical(tvalid_in);
    last_in  = logical(tlast_in);
    k_val    = bitand(uint8(k_in), uint8(15));

    % Accept a new 32-bit word whenever <= 32 valid bits are held
    tready_out = (bit_cnt <= uint8(32));

    q_out         = uint8(0);
    r_out         = uint8(0);
    u_esc_out     = uint16(0);
    is_escape_out = false;
    valid_out     = false;
    last_out      = false;

    hi_cur  = buf_hi;
    lo_cur  = buf_lo;
    cnt_cur = bit_cnt;
    lst_cur = saw_tlast;

    % 1. Load incoming 32-bit word into active buffer slots (cnt_cur <= 32)
    if valid_in && tready_out
        if cnt_cur == uint8(0)
            hi_cur = data_u32;
            lo_cur = uint32(0);
        else
            rem_hi = int32(32) - int32(cnt_cur);
            if rem_hi > int32(0)
                hi_cur = bitor(hi_cur, bitshift(data_u32, -int32(cnt_cur)));
                lo_cur = bitshift(data_u32, rem_hi);
            else
                lo_cur = data_u32;
            end
        end
        cnt_cur = cnt_cur + uint8(32);
        if last_in
            lst_cur = true;
        end
    end

    % 2. Extract top 16 bits from hi_cur (bits 31..16) to count leading zeros
    top16_nibble = uint8(bitshift(hi_cur, -28));
    top16_word   = uint16(bitshift(hi_cur, -16));

    [q_raw, found_stop] = count_leading_zeros_16(top16_word, cnt_cur);

    % 3. Decode either Escape codeword (27 bits) or Normal GR codeword (q + 1 + k bits)
    if found_stop && (q_raw >= Q_MAX)
        req_bits = uint8(27);
        if cnt_cur >= req_bits
            u_esc_out     = uint16(bitand(bitshift(hi_cur, -int32(5)), uint32(2047)));
            q_out         = Q_MAX;
            r_out         = uint8(0);
            is_escape_out = true;
            valid_out     = true;

            [hi_cur, lo_cur, cnt_cur] = consume_bits_64(hi_cur, lo_cur, cnt_cur, req_bits);
        end
    elseif found_stop && (q_raw < Q_MAX)
        req_bits = q_raw + uint8(1) + k_val;
        if cnt_cur >= req_bits
            rem_val = uint8(0);
            if k_val > uint8(0)
                rem_shift = int32(32) - int32(req_bits);
                rem_mask  = bitshift(uint32(1), int32(k_val)) - uint32(1);
                if rem_shift >= int32(0)
                    rem_val = uint8(bitand(bitshift(hi_cur, -rem_shift), rem_mask));
                else
                    neg_rem_shift = -rem_shift;
                    from_hi = bitand(hi_cur, bitshift(uint32(1), neg_rem_shift) - uint32(1));
                    hi_part = bitshift(from_hi, int32(k_val) - neg_rem_shift);
                    lo_part = bitshift(lo_cur, -(int32(32) + rem_shift));
                    rem_val = uint8(bitand(bitor(hi_part, lo_part), rem_mask));
                end
            end

            q_out         = q_raw;
            r_out         = rem_val;
            u_esc_out     = uint16(0);
            is_escape_out = false;
            valid_out     = true;

            [hi_cur, lo_cur, cnt_cur] = consume_bits_64(hi_cur, lo_cur, cnt_cur, req_bits);
        end
    end

    % Assert last_out when final word was seen and no full codeword remains
    if lst_cur && ~valid_out && (cnt_cur == uint8(0) || ...
            (top16_nibble >= uint8(8) && cnt_cur < (uint8(1) + k_val)))
        last_out = true;
        lst_cur  = false;
    end

    buf_hi    = hi_cur;
    buf_lo    = lo_cur;
    bit_cnt   = cnt_cur;
    saw_tlast = lst_cur;
end

% --- Helper 1: Loop-free leading-zero priority detector on top 16 bits ---
function [q_cnt, has_one] = count_leading_zeros_16(w16, avail)
    q_cnt   = uint8(0);
    has_one = false;

    if avail == uint8(0)
        return;
    end

    b15 = (bitand(w16, uint16(32768)) ~= uint16(0));
    b14 = (bitand(w16, uint16(16384)) ~= uint16(0));
    b13 = (bitand(w16, uint16(8192))  ~= uint16(0));
    b12 = (bitand(w16, uint16(4096))  ~= uint16(0));
    b11 = (bitand(w16, uint16(2048))  ~= uint16(0));
    b10 = (bitand(w16, uint16(1024))  ~= uint16(0));
    b9  = (bitand(w16, uint16(512))   ~= uint16(0));
    b8  = (bitand(w16, uint16(256))   ~= uint16(0));
    b7  = (bitand(w16, uint16(128))   ~= uint16(0));
    b6  = (bitand(w16, uint16(64))    ~= uint16(0));
    b5  = (bitand(w16, uint16(32))    ~= uint16(0));
    b4  = (bitand(w16, uint16(16))    ~= uint16(0));
    b3  = (bitand(w16, uint16(8))     ~= uint16(0));
    b2  = (bitand(w16, uint16(4))     ~= uint16(0));
    b1  = (bitand(w16, uint16(2))     ~= uint16(0));
    b0  = (bitand(w16, uint16(1))     ~= uint16(0));

    idx = uint8(16);
    if b15,      idx = uint8(0);
    elseif b14,  idx = uint8(1);
    elseif b13,  idx = uint8(2);
    elseif b12,  idx = uint8(3);
    elseif b11,  idx = uint8(4);
    elseif b10,  idx = uint8(5);
    elseif b9,   idx = uint8(6);
    elseif b8,   idx = uint8(7);
    elseif b7,   idx = uint8(8);
    elseif b6,   idx = uint8(9);
    elseif b5,   idx = uint8(10);
    elseif b4,   idx = uint8(11);
    elseif b3,   idx = uint8(12);
    elseif b2,   idx = uint8(13);
    elseif b1,   idx = uint8(14);
    elseif b0,   idx = uint8(15);
    end

    switch idx
        case uint8(0),  q_cnt = uint8(0);  has_one = (avail >= uint8(1));
        case uint8(1),  q_cnt = uint8(1);  has_one = (avail >= uint8(2));
        case uint8(2),  q_cnt = uint8(2);  has_one = (avail >= uint8(3));
        case uint8(3),  q_cnt = uint8(3);  has_one = (avail >= uint8(4));
        case uint8(4),  q_cnt = uint8(4);  has_one = (avail >= uint8(5));
        case uint8(5),  q_cnt = uint8(5);  has_one = (avail >= uint8(6));
        case uint8(6),  q_cnt = uint8(6);  has_one = (avail >= uint8(7));
        case uint8(7),  q_cnt = uint8(7);  has_one = (avail >= uint8(8));
        case uint8(8),  q_cnt = uint8(8);  has_one = (avail >= uint8(9));
        case uint8(9),  q_cnt = uint8(9);  has_one = (avail >= uint8(10));
        case uint8(10), q_cnt = uint8(10); has_one = (avail >= uint8(11));
        case uint8(11), q_cnt = uint8(11); has_one = (avail >= uint8(12));
        case uint8(12), q_cnt = uint8(12); has_one = (avail >= uint8(13));
        case uint8(13), q_cnt = uint8(13); has_one = (avail >= uint8(14));
        case uint8(14), q_cnt = uint8(14); has_one = (avail >= uint8(15));
        case uint8(15), q_cnt = uint8(15); has_one = (avail >= uint8(16));
        otherwise
            if avail >= uint8(15)
                q_cnt   = uint8(15);
                has_one = (avail >= uint8(16));
            else
                q_cnt   = avail;
                has_one = false;
            end
    end
end

% --- Helper 2: Shift out n_drop bits across two 32-bit registers (hi_in, lo_in) ---
function [hi_out, lo_out, cnt_out] = consume_bits_64(hi_in, lo_in, cnt_in, n_drop)
    drop_s = int32(n_drop);
    if n_drop < uint8(32)
        hi_out = bitor(bitshift(hi_in, drop_s), bitshift(lo_in, -(int32(32) - drop_s)));
        lo_out = bitshift(lo_in, drop_s);
    else
        rem_drop = drop_s - int32(32);
        hi_out   = bitshift(lo_in, rem_drop);
        lo_out   = uint32(0);
    end
    cnt_out = cnt_in - n_drop;
end