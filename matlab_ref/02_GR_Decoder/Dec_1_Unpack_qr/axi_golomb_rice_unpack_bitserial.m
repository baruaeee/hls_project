function [u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_in, reset)
% AXI_GOLOMB_RICE_UNPACK_BITSERIAL Bit-serial Golomb-Rice unpacker with
% 11-bit escape payload support and explicit uint16/uint8 types.

    coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

    persistent bit_buf avail_bits last_flag
    persistent state q_cnt r_shift bit_idx k_latch

    S_Q   = uint8(0);
    S_R   = uint8(1);
    S_ESC = uint8(2);

    if isempty(bit_buf) || logical(reset)
        bit_buf    = uint64(0);
        avail_bits = uint8(0);
        last_flag  = false;
        state      = S_Q;
        q_cnt      = uint8(0);
        r_shift    = uint16(0);
        bit_idx    = uint8(0);
        k_latch    = uint8(0);
    end

    buf_n   = bit_buf;
    avail_n = avail_bits;
    last_n  = last_flag;
    state_n = state;
    q_n     = q_cnt;
    r_n     = r_shift;
    idx_n   = bit_idx;
    k_n     = k_latch;
    u_n     = uint16(0);
    vld_n   = false;

    if avail_n > uint8(0)
        cur_bit = bitand(bitshift(buf_n, -int32(63)), uint64(1));
        buf_n   = bitshift(buf_n, 1);
        avail_n = avail_n - uint8(1);

        if state == S_Q
            if cur_bit == uint64(0)
                if q_cnt < uint8(15)
                    q_n = q_cnt + uint8(1);
                else
                    q_n = uint8(15);
                end
            else
                if q_cnt >= uint8(15)
                    state_n = S_ESC;
                    idx_n   = uint8(0);
                    r_n     = uint16(0);
                else
                    k_clamped = bitand(uint8(k_in), uint8(15));
                    if k_clamped > uint8(8)
                        k_clamped = uint8(8);
                    end
                    k_n     = k_clamped;
                    state_n = S_R;
                    idx_n   = uint8(0);
                    r_n     = uint16(0);
                end
            end

        elseif state == S_R
            r_n = bitor(bitshift(r_shift, 1), uint16(cur_bit));
            if (bit_idx + uint8(1)) >= k_latch
                u_n     = bitor(bitshift(uint16(q_cnt), int32(k_latch)), r_n);
                vld_n   = true;
                q_n     = uint8(0);
                state_n = S_Q;
            else
                idx_n = bit_idx + uint8(1);
            end

        elseif state == S_ESC
            r_n = bitor(bitshift(r_shift, 1), uint16(cur_bit));
            if (bit_idx + uint8(1)) >= uint8(11)
                u_n     = bitand(r_n, uint16(2047));
                vld_n   = true;
                q_n     = uint8(0);
                state_n = S_Q;
            else
                idx_n = bit_idx + uint8(1);
            end
        end
    end

    % AXI refill
    can_accept = (avail_bits <= uint8(32)) && (~last_flag);
    tready_out = can_accept;
    if logical(tvalid_in) && can_accept
        shift_left = int32(32) - int32(avail_n);
        buf_n      = bitor(buf_n, bitshift(uint64(uint32(tdata_in)), shift_left));
        avail_n    = avail_n + uint8(32);
        if logical(tlast_in)
            last_n = true;
        end
    end

    % Commit state
    bit_buf    = buf_n;
    avail_bits = avail_n;
    last_flag  = last_n;
    state      = state_n;
    q_cnt      = q_n;
    r_shift    = r_n;
    bit_idx    = idx_n;
    k_latch    = k_n;

    u_rec     = bitand(u_n, uint16(2047));
    u_valid   = vld_n;
    saw_tlast = last_flag;
end
