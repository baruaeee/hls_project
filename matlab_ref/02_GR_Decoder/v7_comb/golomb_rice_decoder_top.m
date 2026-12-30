function [x_rec, x_valid, tready_out, saw_tlast, ...
    dbg_u, dbg_u_valid, dbg_e, dbg_e_valid, ...
    dbg_k, dbg_pred, dbg_res, dbg_sample_idx] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
% GOLOMB_RICE_DECODER_TOP Combined Stages 3-5 decoder.
% Predictor is valid-gated (see neuron_predictor patch).

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum
persistent k_use_reg
persistent e_pipe pred_pipe x_pipe valid_pipe
persistent sample_idx

if isempty(u_hist) || reset
    u_hist      = uint16(4 * ones(1,8));
    win_sum     = uint32(32);
    k_use_reg   = uint8(0);
    e_pipe      = int16(zeros(1,8));
    pred_pipe   = int16(zeros(1,8));
    x_pipe      = int16(zeros(1,8));
    valid_pipe  = false(1,8);
    sample_idx  = uint32(0);
end

% ---- k from CURRENT window, registered one cycle ahead ----
avg_u = bitshift(win_sum, -3);
if avg_u > uint32(511), avg_u = uint32(511); end
k_comb = uint8(0);
for b = int32(8):-1:int32(0)
    if bitand(avg_u, bitshift(uint32(1), b)) ~= uint32(0)
        k_comb = uint8(b); break;
    end
end
if k_comb > uint8(8), k_comb = uint8(8); end
k_use     = k_use_reg;
k_use_reg = k_comb;

% ---- unpacker ----
coder.hdl.literaltext("#pragma HLS inline off");
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial( ...
    tdata_in, tvalid_in, tlast_in, k_use, reset);

% ---- window update ----
if u_valid && ~reset
    [u_hist, win_sum] = calc_rice_k_step(u_rec, u_hist, win_sum);
    sample_idx = sample_idx + uint32(1);
end

% ---- ZigZag inverse ----
coder.hdl.literaltext("#pragma HLS inline off");
e_comb = unsigned_to_signed(u_rec);

% ---- push into sample-gated pipes ----
% These pipes are 8 deep to absorb the predictor's 8-cycle latency.
% Pushing only on u_valid keeps the pipes sample-aligned, not cycle-aligned.
if u_valid
    e_pipe    = [e_comb,   e_pipe(1:7)];
    pred_pipe = [pred_now, pred_pipe(1:7)];
    x_pipe    = [x_curr,   x_pipe(1:7)];
end
valid_pipe = [u_valid, valid_pipe(1:7)];

% ---- predictor, valid-gated, fed the reconstructed x (8 samples ago) ----
coder.hdl.literaltext("#pragma HLS inline off");
[res_now, pred_now] = neuron_predictor(x_pipe(8), valid_pipe(8), reset);

% ---- reconstruct current sample ----
% pred_now is the encoder's prediction for the current sample.
x_curr = pred_now + e_comb;

% ---- debug taps ----
coder.hdl.literaltext("#pragma HLS REGISTER");
dbg_u          = bitand(u_rec, uint16(2047));
dbg_u_valid    = u_valid;
dbg_e          = e_comb;
dbg_e_valid    = u_valid;
dbg_k          = k_use;
dbg_pred       = pred_now;
dbg_res        = res_now;
dbg_sample_idx = sample_idx;

x_rec   = x_curr;
x_valid = u_valid;
end