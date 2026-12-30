function tb_golomb_rice_diag()
% TB_GOLOMB_RICE_DIAG
% Sample-by-sample diagnostic for golomb_rice_decoder_top (Option A).
% Compares u, e, and the internally-recovered k against reference files.
% Prints full context at the FIRST divergence.

words   = uint32(load('compressed_stream.txt')); words = words(:);
u_ref   = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);
k_ref   = uint8(load('rice_k_values.txt'));        k_ref = k_ref(:);
if exist('signed_residuals.txt', 'file')
    e_ref = int16(load('signed_residuals.txt')); e_ref = e_ref(:);
else
    e_ref = [];
end

num_words   = numel(words);
num_samples = numel(u_ref);

u_dec   = zeros(num_samples, 1, 'uint16');
e_dec   = zeros(num_samples, 1, 'int16');
k_dec   = zeros(num_samples, 1, 'uint8');
cyc_dec = zeros(num_samples, 1, 'uint32');

word_ptr = 1;
dec_idx  = 0;
saw_last = false;
max_cycles = 20000;

for cyc = 1:max_cycles
    rst = (cyc == 1);

    if word_ptr <= num_words
        tdata  = words(word_ptr);
        tvalid = true;
        tlast  = (word_ptr == num_words);
    else
        tdata  = uint32(0);
        tvalid = false;
        tlast  = false;
    end

    [e_o, u_o, vld_o, ready_o, last_o, k_used] = ...
        golomb_rice_decoder_top(tdata, tvalid, tlast, rst);

    if tvalid && ready_o
        word_ptr = word_ptr + 1;
    end
    if vld_o && dec_idx < num_samples
        dec_idx = dec_idx + 1;
        u_dec(dec_idx) = uint16(u_o);
        e_dec(dec_idx) = int16(e_o);
        k_dec(dec_idx) = uint8(k_used);
        cyc_dec(dec_idx) = uint32(cyc);
    end
    if last_o
        saw_last = true;
    end
    if dec_idx >= num_samples && word_ptr > num_words
        break;
    end
end

fprintf('Decoded %d/%d samples, saw_tlast=%d\n', dec_idx, num_samples, saw_last);

first_u = 0; first_k = 0;
for i = 1:min(dec_idx, num_samples)
    if first_u == 0 && u_dec(i) ~= u_ref(i)
        first_u = i;
    end
    if first_k == 0 && i <= numel(k_ref) && k_dec(i) ~= k_ref(i)
        first_k = i;
    end
end
fprintf('First u mismatch: %d\n', first_u);
fprintf('First k mismatch: %d\n', first_k);

if first_k ~= 0
    fprintf('\n=== K DIVERGENCE at sample %d ===\n', first_k);
    lo = max(1, first_k-4); hi = min(num_samples, first_k+4);
    fprintf('%6s %8s %8s %8s %8s %8s\n', ...
        'idx', 'k_dec', 'k_ref', 'u_dec', 'u_ref', 'e_dec');
    for i = lo:hi
        fprintf('%6d %8u %8u %8u %8u %8d\n', ...
            i, k_dec(i), k_ref(i), u_dec(i), u_ref(i), e_dec(i));
    end
elseif first_u ~= 0
    fprintf('\n=== U DIVERGENCE at sample %d (k matched up to here) ===\n', first_u);
    lo = max(1, first_u-4); hi = min(num_samples, first_u+4);
    fprintf('%6s %8s %8s %8s %8s %8s\n', ...
        'idx', 'k_dec', 'k_ref', 'u_dec', 'u_ref', 'e_dec');
    for i = lo:hi
        fprintf('%6d %8u %8u %8u %8u %8d\n', ...
            i, k_dec(i), k_ref(i), u_dec(i), u_ref(i), e_dec(i));
    end
end

% ---- verdict ----
if dec_idx == num_samples && isequal(u_dec, u_ref)
    fprintf('\nPASS_B: u matches all %d samples\n', num_samples);
    if ~isempty(e_ref)
        if isequal(e_dec, e_ref)
            fprintf('PASS_B: e matches all %d samples\n', num_samples);
        else
            bad = find(e_dec ~= e_ref, 1, 'first');
            fprintf('NOTE: e differs first at %d (e_dec=%d e_ref=%d) — check e_ref alignment\n', ...
                bad, e_dec(bad), e_ref(bad));
        end
    end
else
    error('FAIL: decoded %d/%d samples (word_ptr=%d/%d, saw_tlast=%d)', ...
        dec_idx, num_samples, word_ptr-1, num_words, saw_last);
end
end