% TB_UNSIGNED_TO_SIGNED Round-trip testbench for unsigned_to_signed.m
% using residuals_data_2.txt.

clear; clc;

filename = 'residuals_data.txt';
if ~isfile(filename)
    error('Cannot find %s in the current folder.', filename);
end

residuals_ref = double(load(filename));
residuals_ref = residuals_ref(:);
num_samples   = numel(residuals_ref);

unsigned_vals = zeros(num_samples, 1);
reconstructed = zeros(num_samples, 1);

% 1. Forward map (signed -> unsigned) then reverse map (unsigned -> signed)
for n = 1:num_samples
    u_n = signed_to_unsigned(residuals_ref(n));
    unsigned_vals(n) = u_n;
    reconstructed(n) = unsigned_to_signed(u_n);
end

% 2. Save mapped unsigned stream if needed downstream
out_filename = 'unsigned_residuals_2.txt';
fid = fopen(out_filename, 'w');
fprintf(fid, '%d\n', unsigned_vals);
fclose(fid);

% 3. Verify lossless round-trip
max_err = max(abs(residuals_ref - reconstructed));

fprintf('=== Unsigned-to-Signed (Inverse ZigZag) Verification ===\n');
fprintf('Stimulus File           : %s\n', filename);
fprintf('Total Samples Processed : %d\n', num_samples);
fprintf('Signed Range            : [%g, %g]\n', min(residuals_ref), max(residuals_ref));
fprintf('Unsigned Range          : [%g, %g]\n', min(unsigned_vals), max(unsigned_vals));
fprintf('Max Round-Trip Error    : %g (Must be 0)\n', max_err);
fprintf('Saved unsigned stream   : %s\n', out_filename);

if max_err ~= 0
    error('Verification failed: Round-trip reconstruction mismatch!');
end

% 4. Plot original vs. reconstructed signed residuals
figure('Name', 'Inverse ZigZag Round-Trip Check', 'Position', [100, 100, 850, 500]);

subplot(2,1,1);
plot(1:num_samples, residuals_ref, 'b-', 'LineWidth', 1.2, 'DisplayName', 'Original e[n]');
hold on;
plot(1:num_samples, reconstructed, 'r--', 'LineWidth', 1.0, 'DisplayName', 'Reconstructed e\_rec[n]');
title('Signed Residuals: Original vs. Reconstructed');
xlabel('Sample Index [n]');
ylabel('Signed Value');
legend('Location', 'best');
grid on;

subplot(2,1,2);
plot(1:num_samples, residuals_ref - reconstructed, 'k-', 'LineWidth', 1.0);
title('Reconstruction Error (e[n] - e\_rec[n])');
xlabel('Sample Index [n]');
ylabel('Error');
grid on;