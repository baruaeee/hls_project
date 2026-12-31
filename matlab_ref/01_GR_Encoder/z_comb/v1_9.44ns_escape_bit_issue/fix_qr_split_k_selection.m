function [q_out, r_out, k_out, escape_flag, recon_u, exact_ok] = fix_qr_split_k_selection(u, k_in, opts)
%FIX_QR_SPLIT_K_SELECTION Safe Rice/Golomb (q, r) split with k selection & escape handling.
%
%   u:           non-negative integer (scalar or vector), e.g. 644
%   k_in:        initial/candidate k (scalar or vector), e.g. 1 (or [] for auto)
%   opts:        optional struct with fields:
%                  .q_bits       (default 8)   -> max representable q = 2^q_bits - 1
%                  .k_min        (default 0)
%                  .k_max        (default 15)
%                  .q_escape_th  (default 15)  -> matches report "escape count (q>=15)"
%                  .auto_select_k(default true)-> raise k if q would saturate
%                  .mode         (default 'escape_and_clamp')
%                                  'escape_and_clamp' : keeps q_out <= q_max, sets escape_flag
%                                  'widen_k_exact'    : raises k so q <= q_max and exact split holds
%
%   NOTE ON BITSTREAM RECONSTRUCTION:
%   If your wire format only transmits q_out (clamped to q_max), exact u
%   recovery is impossible for extreme outliers unless you emit an escape
%   prefix + full residual/uncompressed word (or widen k/q in the header).

if nargin < 3 || isempty(opts), opts = struct(); end
q_bits       = get_opt(opts, 'q_bits', 8);
k_min        = get_opt(opts, 'k_min', 0);
k_max        = get_opt(opts, 'k_max', 15);
q_escape_th  = get_opt(opts, 'q_escape_th', 15);
auto_select  = get_opt(opts, 'auto_select_k', true);
mode         = get_opt(opts, 'mode', 'escape_and_clamp');

u = double(u(:));
n = numel(u);
if isempty(k_in)
    k_vec = repmat(k_min, n, 1);
else
    k_vec = double(k_in(:));
    if isscalar(k_vec), k_vec = repmat(k_vec, n, 1); end
end

q_max = 2^q_bits - 1;

q_out       = zeros(n, 1);
r_out       = zeros(n, 1);
k_out       = zeros(n, 1);
escape_flag = false(n, 1);
recon_u     = zeros(n, 1);
exact_ok    = false(n, 1);

for i = 1:n
    ui = max(0, floor(u(i)));
    k  = min(max(floor(k_vec(i)), k_min), k_max);

    % Compute initial quotient/remainder
    q = floor(ui / (2^k));

    % Select k so q does not saturate q_max (when enabled)
    if auto_select
        while (q > q_max) && (k < k_max)
            k = k + 1;
            q = floor(ui / (2^k));
        end
    end

    % Flag escape condition (matches HLS report tracking q >= 15)
    escape_flag(i) = (q >= q_escape_th) || (q > q_max);

    switch mode
        case 'widen_k_exact'
            % If still > q_max at k_max, fall back to clamped q_max
            q_clamped = min(q, q_max);
            k_out(i)  = k;
            q_out(i)  = q_clamped;
            r_out(i)  = ui - q_clamped * (2^k);
            recon_u(i)= q_out(i) * (2^k_out(i)) + r_out(i);
            exact_ok(i) = (recon_u(i) == ui) && (q <= q_max);

        case 'escape_and_clamp'
            q_clamped = min(q, q_max);
            k_out(i)  = k;
            q_out(i)  = q_clamped;
            % Keep r in [0, 2^k - 1]; if clamped, r is ui mod 2^k
            r_out(i)  = mod(ui, 2^k);
            recon_u(i)= q_out(i) * (2^k_out(i)) + r_out(i);
            exact_ok(i) = (recon_u(i) == ui);

        otherwise
            error('Unknown mode: %s', mode);
    end
end
end

function val = get_opt(s, field, default)
if isfield(s, field) && ~isempty(s.(field))
    val = s.(field);
else
    val = default;
end
end
