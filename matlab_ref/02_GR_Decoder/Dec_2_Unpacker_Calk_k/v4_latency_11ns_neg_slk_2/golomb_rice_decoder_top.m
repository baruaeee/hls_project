function [u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
% GOLOMB_RICE_DECODER_TOP Zero-lag backward-adaptive Golomb-Rice decoder.
% Single stateful owner for Fixed-Point Converter / HLS compatibility.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum k_reg;

if isempty(u_hist) || logical(reset)
    u_hist  = repmat(uint16(4), 1, 8);
    win_sum = uint32(32); % 8 * 4
    k_reg   = uint8(2);   % floor(32 / 8) = 4 -> k = 2
end

% 1) Unpack using the committed k_reg (preserves exact bitstream framing)
[u_rec_16, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial( ...
    tdata_in, tvalid_in, tlast_in, k_reg, reset);

u_rec = bitand(uint16(u_rec_16), uint16(2047)); % 11-bit payload range [0..2047]

% 2) Zero-lag backward-adaptive update when a symbol is emitted
if logical(u_valid) && ~logical(reset)
    [u_hist, win_sum, k_reg] = calc_rice_k_step(u_rec, u_hist, win_sum);
end
end
