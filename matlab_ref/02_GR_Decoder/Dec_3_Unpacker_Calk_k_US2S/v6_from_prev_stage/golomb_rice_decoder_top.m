function [e_rec, u_rec, u_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_hist win_sum e_reg k_reg
if isempty(u_hist) || logical(reset)
    u_hist  = uint16(4 * ones(1, 8));
    win_sum = uint32(32);
    e_reg   = int16(0);
    k_reg   = uint8(2); % initial k for avg_u = 32 >> 3 = 4
end

% ---- unpacker consumes REGISTERED k_reg (breaks combinational loop) ----
[u_rec, u_valid, tready_out, saw_tlast] = ...
    axi_golomb_rice_unpack_bitserial(tdata_in, tvalid_in, tlast_in, k_reg, reset);

% ---- estimator update strictly on u_rec / u_valid ----
if u_valid && ~logical(reset)
    oldest  = uint32(u_hist(8));
    u_hist  = [uint16(u_rec), u_hist(1:7)];
    win_sum = win_sum - oldest + uint32(u_rec);
    e_reg   = unsigned_to_signed_fixpt(u_rec);

    % Registered LUT-based k update (avoids deep priority-mux chain in HLS)
    avg_u = bitshift(win_sum, -3);
    k_reg = compute_k_lut(avg_u);
end

e_rec = e_reg;
end

function k_out = compute_k_lut(avg_u)
%#codegen
% Maps avg_u = win_sum >> 3 to floor(log2(avg_u)) clamped to [0, 8].
u = uint32(avg_u);
if u >= uint32(256)
    k_out = uint8(8);
elseif u >= uint32(128)
    k_out = uint8(7);
elseif u >= uint32(64)
    k_out = uint8(6);
elseif u >= uint32(32)
    k_out = uint8(5);
elseif u >= uint32(16)
    k_out = uint8(4);
elseif u >= uint32(8)
    k_out = uint8(3);
elseif u >= uint32(4)
    k_out = uint8(2);
elseif u >= uint32(2)
    k_out = uint8(1);
else
    k_out = uint8(0);
end
end

function e_out = unsigned_to_signed_fixpt(u_in)
%#codegen
u16   = bitand(uint16(u_in), uint16(2047));
lsb   = bitand(u16, uint16(1));
half  = int16(bitshift(u16, -1));
mask  = int16(0) - int16(lsb);
e_out = bitxor(half, mask);
end
