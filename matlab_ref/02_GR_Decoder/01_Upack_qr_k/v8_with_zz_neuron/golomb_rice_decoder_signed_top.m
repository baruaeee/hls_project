function [e_rec, e_valid, tready_out, saw_tlast] = ...
    golomb_rice_decoder_signed_top(tdata_in, tvalid_in, tlast_in, reset)
%#codegen
% Wraps golomb_rice_decoder_top without modifying its internal logic or timing.
% Registers u_rec/u_valid/saw_tlast at the boundary so unsigned_to_signed
% sits off the critical unpacker/win_sum loop.

coder.hdl.literaltext("#pragma HLS PIPELINE II=1");

persistent u_rec_q u_valid_q last_q
if isempty(u_rec_q) || logical(reset)
    u_rec_q   = uint16(0);
    u_valid_q = false;
    last_q    = false;
end

% Stage 0 (untouched): unpacker + backward-adaptive k estimator
[u_rec, u_valid, tready_out, saw_tlast_raw] = ...
    golomb_rice_decoder_top(tdata_in, tvalid_in, tlast_in, reset);

% Stage 1: inverse ZigZag on registered outputs
if u_valid_q
    e_rec   = unsigned_to_signed(u_rec_q);
    e_valid = true;
else
    e_rec   = int16(0);
    e_valid = false;
end
saw_tlast = last_q;

% Boundary pipeline registers (breaks timing path)
if logical(reset)
    u_rec_q   = uint16(0);
    u_valid_q = false;
    last_q    = false;
else
    u_rec_q   = u_rec;
    u_valid_q = u_valid;
    last_q    = saw_tlast_raw;
end
end

function e_out = unsigned_to_signed(u_in)
%#codegen
u16  = bitand(uint16(u_in), uint16(2047));
lsb  = bitand(u16, uint16(1));
half = bitshift(u16, -1);
mask = int16(0) - int16(lsb);
e_out = bitxor(int16(half), mask);
end
