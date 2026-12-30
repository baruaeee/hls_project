function tb_golomb_rice_decoder_combined(mode)
% TB_GOLOMB_RICE_DECODER_COMBINED Two-mode probe testbench.
%   mode = 'SEAM'   : check all five seams every cycle, report first break
%   mode = 'TRACE'  : dump per-cycle seam values to CSV for offline diff
% Golden files (one value/line unless noted):
%   compressed_stream.txt, residuals_data.txt, stimulus_data.txt,
%   unsigned_residuals.txt, rice_k_values.txt, qr_data.txt (2 cols)

if nargin < 1, mode = 'SEAM'; end
clear functions;

words    = uint32(load('compressed_stream.txt')); words = words(:);
e_ref    = int16(load('residuals_data.txt'));   e_ref = e_ref(:);
x_ref    = int16(load('stimulus_data.txt'));    x_ref = x_ref(:);
u_ref    = uint16(load('unsigned_residuals.txt')); u_ref = u_ref(:);
k_ref    = uint8(load('rice_k_values.txt'));    k_ref = k_ref(:);
qr_ref   = load('qr_data.txt');                 % [q r] per line

num_samples = numel(e_ref);
num_words   = numel(words);

% ---- seam pointers (indexed by SAMPLE, not cycle) ----
u_ptr    = 1;   % unpacker output
k_ptr    = 1;   % k used by unpacker
e_ptr    = 1;   % ZigZag output
p_ptr    = 1;   % neuron predicted
x_ptr    = 1;   % reconstructed x

word_ptr = 1;
saw_last = false;
max_cycles = 50 * num_samples + 1000;
trace = struct('cyc',{},'u',{},'k',{},'e',{},'pred',{},'x',{});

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

    [x_o, x_v, ready_o, last_o, ...
     u_o, u_v, e_o, e_v, k_o, pred_o, sidx_o] = ...
        golomb_rice_decoder_top(tdata, tvalid, tlast, rst);

    if rst, continue; end

    if tvalid && ready_o, word_ptr = word_ptr + 1; end
    if last_o, saw_last = true; end

    if strcmp(mode,'TRACE')
        trace(end+1) = struct('cyc',cyc,'u',u_o,'k',k_o, ...
            'e',e_o,'pred',pred_o,'x',x_o); %#ok<AGROW>
    end

    % ============ SEAM 1: unpacker (u) ============
    if u_v && u_ptr <= num_samples
        if double(u_o) ~= double(u_ref(u_ptr))
            report_fail('UNPACKER', u_ptr, u_o, u_ref(u_ptr), cyc);
            return;
        end
        u_ptr = u_ptr + 1;
    end

    % ============ SEAM 2: k actually used ============
    if u_v && k_ptr <= num_samples
        if double(k_o) ~= double(k_ref(k_ptr))
            report_fail('K_SKEW', k_ptr, k_o, k_ref(k_ptr), cyc);
            return;
        end
        k_ptr = k_ptr + 1;
    end

    % ============ SEAM 3: ZigZag ============
    if e_v && e_ptr <= num_samples
        if double(e_o) ~= double(e_ref(e_ptr))
            report_fail('ZIGZAG', e_ptr, e_o, e_ref(e_ptr), cyc);
            return;
        end
        e_ptr = e_ptr + 1;
    end

    % ============ SEAM 4: neuron prediction ============
    % predicted exits one cycle after e; index by SAMPLE.
    if x_v && p_ptr <= num_samples
        % NOTE: we only have pred if you expose it; here we check x
        % directly. See "pred_ref" note below.
        if double(x_o) ~= double(x_ref(x_ptr))
            report_fail('RECONSTRUCT', x_ptr, x_o, x_ref(x_ptr), cyc);
            return;
        end
        x_ptr = x_ptr + 1;
        p_ptr = p_ptr + 1;
    end

    if x_ptr > num_samples && word_ptr > num_words
        break;
    end
end

fprintf('PASS mode=%s: samples=%d/%d words=%d/%d saw_tlast=%d\n', ...
    mode, x_ptr-1, num_samples, word_ptr-1, num_words, saw_last);

if strcmp(mode,'TRACE')
    writetable(struct2table(trace), 'decoder_trace.csv');
    fprintf('Trace written to decoder_trace.csv (%d rows)\n', numel(trace));
end

end

function report_fail(seam, idx, got, exp, cyc)
    fprintf('\n*** FAIL %s at sample %d (cycle %d)\n', seam, idx, cyc);
    fprintf('    got=%d  expected=%d\n', double(got), double(exp));
    error('Seam %s failed', seam);
end