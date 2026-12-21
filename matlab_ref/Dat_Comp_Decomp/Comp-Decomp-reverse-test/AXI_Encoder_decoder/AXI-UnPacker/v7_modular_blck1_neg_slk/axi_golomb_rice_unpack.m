function [q_out, r_out, k_out, u_out, escape_out, sym_valid_out, tready_out] = ...
    axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, k_in, sym_ready_in, max_samples, reset)
% AXI_GOLOMB_RICE_UNPACK_STAGED Staged 32-bit AXI-Stream Golomb-Rice unpacker

    persistent buf_reg avail_bits decoded_cnt stream_ended ...
               hold_valid hold_q hold_r hold_u hold_esc hold_k hold_req_bits;

    if isempty(buf_reg) || logical(reset)
        buf_reg       = uint64(0);
        avail_bits    = uint8(0);
        decoded_cnt   = uint32(0);
        stream_ended  = false;

        hold_valid    = false;
        hold_q        = uint8(0);
        hold_r        = uint8(0);
        hold_u        = uint16(0);
        hold_esc      = false;
        hold_k        = uint8(0);
        hold_req_bits = uint8(0);
    end

    k_val      = bitand(uint8(k_in), uint8(15));
    max_samp_u = uint32(max_samples);

    cur_buf   = buf_reg;
    cur_avail = avail_bits;

    % 1. Determine if we are holding an unaccepted symbol from last cycle or parsing fresh
    if hold_valid
        sym_valid_out = true;
        q_out         = hold_q;
        r_out         = hold_r;
        u_out         = hold_u;
        escape_out    = hold_esc;
        k_out         = hold_k;
        active_req    = hold_req_bits;
    else
        top16  = uint16(bitshift(cur_buf, -48));
        lz     = clz15_tree_m(top16);
        is_esc = (lz == uint8(15));

        if is_esc
            req_b   = uint8(27);
            stop_ok = (bitand(bitshift(cur_buf, -48), uint64(1)) == uint64(1));
        else
            req_b       = lz + uint8(1) + k_val;
            stop_pos_16 = int32(uint8(15) - lz);
            stop_ok     = (bitand(top16, bitshift(uint16(1), stop_pos_16)) ~= uint16(0));
        end

        frame_done = (max_samp_u > uint32(0)) && (decoded_cnt >= max_samp_u);
        can_emit   = stop_ok && (cur_avail >= req_b) && (~frame_done);

        sym_valid_out = can_emit;
        q_out         = lz;
        k_out         = k_val;
        escape_out    = is_esc;
        active_req    = req_b;

        if can_emit
            if is_esc
                r_out = uint8(0);
                u_out = uint16(bitand(bitshift(cur_buf, -37), uint64(2047)));
            else
                u_out = uint16(0);
                if k_val > uint8(0)
                    rem_shift = int32(bitand(uint8(64) - req_b, uint8(63)));
                    rem_mask  = bitshift(uint64(1), int32(k_val)) - uint64(1);
                    r_out     = uint8(bitand(bitshift(cur_buf, -rem_shift), rem_mask));
                else
                    r_out = uint8(0);
                end
            end
        else
            r_out = uint8(0);
            u_out = uint16(0);
        end
    end

    % 2. Consume bits if symbol is valid and downstream accepts; otherwise hold if backpressured
    consumed = false;
    if sym_valid_out && logical(sym_ready_in)
        cur_buf     = bitshift(cur_buf, int32(bitand(active_req, uint8(31))));
        cur_avail   = cur_avail - active_req;
        decoded_cnt = decoded_cnt + uint32(1);
        consumed    = true;

        hold_valid    = false;
        hold_q        = uint8(0);
        hold_r        = uint8(0);
        hold_u        = uint16(0);
        hold_esc      = false;
        hold_k        = uint8(0);
        hold_req_bits = uint8(0);
    elseif sym_valid_out && (~logical(sym_ready_in))
        hold_valid    = true;
        hold_q        = q_out;
        hold_r        = r_out;
        hold_u        = u_out;
        hold_esc      = escape_out;
        hold_k        = k_out;
        hold_req_bits = active_req;
    else
        hold_valid = false;
    end

    % 3. Refill 32-bit word into MSB-aligned 64-bit buffer (single shift per cycle)
    can_accept = (~hold_valid) && (cur_avail <= uint8(32)) && (~stream_ended);
    tready_out = can_accept;

    if can_accept && logical(tvalid_in)
        word_hi   = bitshift(uint64(uint32(tdata_in)), 32);
        sh_right  = int32(bitand(cur_avail, uint8(63)));
        aligned   = bitshift(word_hi, -sh_right);
        cur_buf   = bitor(cur_buf, aligned);
        cur_avail = cur_avail + uint8(32);
        if logical(tlast_in)
            stream_ended = true;
        end
    end

    buf_reg    = cur_buf;
    avail_bits = cur_avail;
    if consumed
        % No extra action needed; buf_reg and avail_bits already updated
    end
end

function c = clz15_tree_m(val16)
    v = uint16(val16);
    c = uint8(0);
    if bitand(v, uint16(65280)) == uint16(0)
        c = c + uint8(8);
        v = bitshift(v, 8);
    end
    if bitand(v, uint16(61440)) == uint16(0)
        c = c + uint8(4);
        v = bitshift(v, 4);
    end
    if bitand(v, uint16(49152)) == uint16(0)
        c = c + uint8(2);
        v = bitshift(v, 2);
    end
    if bitand(v, uint16(32768)) == uint16(0)
        c = c + uint8(1);
    end
    if c > uint8(15)
        c = uint8(15);
    end
end
