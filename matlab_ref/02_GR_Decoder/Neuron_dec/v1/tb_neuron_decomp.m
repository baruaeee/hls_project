% TB_NEURON_DECOMP End-to-end round-trip testbench with MU_STEP sweep
% and residual export/comparison against residuals_data.txt.

clear; clc; close all;

%% 1. Test Signal (11-bit signed range [-1024, 1023])
N = 512;
t = (0:N-1)';
x_in = round( ...
    350 * sin(2*pi*0.015*t + 0.0001*(t.^2)) + ...
    120 * sawtooth(2*pi*0.005*t, 0.5) + ...
    200 * (t >= 200) - 150 * (t >= 380) + ...
    12 * randn(N, 1) );
x_in = max(min(x_in, 1023), -1024);

%% 2. Sweep MU_STEP Values in Temporary Working Copies
mu_list = [1/4096, 1/2048, 1/1024, 1/512];
tmp_dir = tempname;
mkdir(tmp_dir);
cleanup_obj = onCleanup(@() cleanup_temp(tmp_dir));

pred_src = fileread('neuron_predictor.m');
dec_src  = fileread('neuron_decompressor.m');

addpath(tmp_dir);

res_save_file = 'residuals_data.txt';
saved_baseline_res = [];

fprintf('%-12s | %-10s | %-12s | %-12s | %-10s | %-10s\n', ...
    'MU_STEP', 'Max|x_err|', 'TransPeak', 'SettledRMS', 'Bits/Samp', 'Est. CR');
fprintf('%s\n', repmat('-', 1, 78));

for idx = 1:numel(mu_list)
    mu_val = mu_list(idx);
    mu_str = sprintf('1/%d', round(1/mu_val));

    [p_code, p_matched_line, ok_p] = replace_mu_step_line(pred_src, mu_str);
    [d_code, d_matched_line, ok_d] = replace_mu_step_line(dec_src,  mu_str);

    if ~ok_p || ~ok_d
        warning('Could not find an MU_STEP assignment line (pred_ok=%d, dec_ok=%d).', ok_p, ok_d);
    end

    fid_p = fopen(fullfile(tmp_dir, 'neuron_predictor.m'), 'w');
    fwrite(fid_p, p_code);
    fclose(fid_p);

    fid_d = fopen(fullfile(tmp_dir, 'neuron_decompressor.m'), 'w');
    fwrite(fid_d, d_code);
    fclose(fid_d);

    % Clear persistent states and reload patched functions from tmp_dir
    clear neuron_predictor neuron_decompressor;

    % Measure latencies for this run
    imp_in = zeros(24, 1);
    imp_in(2) = 100;
    neuron_predictor(0, true);
    imp_res  = zeros(24, 1);
    imp_pred = zeros(24, 1);
    for k = 1:24
        [imp_res(k), imp_pred(k)] = neuron_predictor(imp_in(k), k == 1);
    end
    lat_res  = find(imp_res ~= 0, 1, 'first') - 2;
    lat_pred = find(imp_pred ~= 0, 1, 'first') - 2;

    % Run wired predictor -> decompressor round-trip
    neuron_predictor(0, true);
    neuron_decompressor(0, 0, true);
    res_out   = zeros(N, 1);
    x_rec_out = zeros(N, 1);
    for k = 1:N
        rst = (k == 1);
        [res_out(k), pred_k] = neuron_predictor(x_in(k), rst);
        [x_rec_out(k), ~]    = neuron_decompressor(res_out(k), pred_k, rst);
    end

    % Find reconstruction lag and verify 100% settled recovery
    best_lag = 0;
    best_err = inf;
    for lag = 0:16
        if (1 + lag) <= N
            err = max(abs(x_rec_out((1+lag):N) - x_in(1:(N-lag))));
            if err < best_err
                best_err = err;
                best_lag = lag;
            end
        end
    end

    trans_win   = min(lat_res + 1, N):min(lat_res + 40, N);
    settled_win = min(lat_res + 80, N):N;

    trans_peak  = max(abs(res_out(trans_win)));
    settled_rms = rms(double(res_out(settled_win)));

    max_abs_res = max(abs(res_out(min(lat_res+1, N):N)));
    bits_samp   = max(1, ceil(log2(double(max_abs_res) + 1)) + 1);
    est_cr      = 11 / bits_samp;

    fprintf('%-12s | %-10g | %-12g | %-12.2f | %-10d | %-10.2fx\n', ...
        mu_str, best_err, trans_peak, settled_rms, bits_samp, est_cr);
    fprintf('   [pred] %s\n   [dec ] %s\n', strtrim(p_matched_line), strtrim(d_matched_line));

    % Save first (1/4096) residuals as baseline and compare against existing file if present
    if idx == 1
        saved_baseline_res = round(res_out(:));
        if isfile(res_save_file)
            ref_res = load(res_save_file);
            cmp_len = min(numel(saved_baseline_res), numel(ref_res));
            res_diff = max(abs(saved_baseline_res(1:cmp_len) - ref_res(1:cmp_len)));
            fprintf('   [compare vs %s over %d samples] max |diff| = %g\n', ...
                res_save_file, cmp_len, res_diff);
        end
        writematrix(saved_baseline_res, res_save_file);
        fprintf('   [saved] Wrote %d residuals to %s\n', numel(saved_baseline_res), res_save_file);
    end
end

function [new_src, matched_line, found] = replace_mu_step_line(src_text, mu_str)
    lines = splitlines(string(src_text));
    found = false;
    matched_line = "";

    for i = 1:numel(lines)
        ln = lines(i);
        trimmed = strtrim(ln);
        if startsWith(trimmed, "%")
            continue;
        end
        tok = regexp(ln, '^(\s*MU_STEP\s*=\s*)([^;%\r\n]+)(;?)([^\r\n]*)$', 'tokens', 'once');
        if ~isempty(tok)
            semi = tok{3};
            if strlength(semi) == 0
                semi = ";";
            end
            lines(i) = tok{1} + string(mu_str) + semi + tok{4};
            matched_line = lines(i);
            found = true;
            break;
        end
    end

    new_src = char(join(lines, newline));
end

function cleanup_temp(d)
    warning('off', 'MATLAB:RMPATH:DirNotFound');
    rmpath(d);
    if exist(d, 'dir')
        rmdir(d, 's');
    end
end