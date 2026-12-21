%#codegen
function [q_out, stop_found, is_escape, prefix_len, ...
    top_window, avail_bits, tready_out, window_valid, eof_stream] = ...
    axi_golomb_rice_unpack(tdata_in, tvalid_in, tlast_in, ...
    consume_en, consume_cnt, reset)
% AXI_GOLOMB_RICE_UNPACK Block 1 + Block 2 with a registered stage boundary
% to break the 64-bit buffer shift-merge and unary-tree critical paths.

persistent win_q win_avail win_valid win_eof stage_init
if isempty(stage_init) || reset
    win_q      = uint32(0);
    win_avail  = uint8(0);
    win_valid  = false;
    win_eof    = false;
    stage_init = true;
end

% Stage A (Block 1): 32-bit AXI-Stream intake & 64-bit buffer update
[top_w_cur, avail_cur, tready_out, w_vld_cur, eof_cur] = ...
    axi_stream_bit_feeder(tdata_in, tvalid_in, tlast_in, ...
    consume_en, consume_cnt, reset);

% Stage B (Block 2): Scan previous cycle's registered window
if win_valid
    [q_raw, stop_raw, esc_raw, plen_raw] = scan_unary_q(win_q);
    q_out      = q_raw;
    stop_found = stop_raw;
    is_escape  = esc_raw;
    prefix_len = plen_raw;
else
    q_out      = uint8(0);
    stop_found = false;
    is_escape  = false;
    prefix_len = uint8(0);
end

% Drive stage-aligned window outputs
top_window   = win_q;
avail_bits   = win_avail;
window_valid = win_valid;
eof_stream   = win_eof;

% Register current Block 1 window for next cycle's Block 2 scan
win_q     = top_w_cur;
win_avail = avail_cur;
win_valid = w_vld_cur;
win_eof   = eof_cur;
end