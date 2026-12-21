function tb_bit_feeder_stage1()
% TB_BIT_FEEDER_STAGE1 Verification testbench for registered-tready bit_feeder_stage1.

reset_dut();

% 1. Reset state check
[win, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(0), false, false, uint8(0), false, true);
assert(win == uint32(0), 'Reset: expected msb_window_32 = 0');
assert(avail == uint8(0), 'Reset: expected avail_out = 0');
assert(ready == true, 'Reset: expected tready_out = true');
assert(eos == false, 'Reset: expected end_of_stream = false');

% 2. Push Word 1 (0xA5A50000): avail becomes 32, registered ready stays true
[win, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(hex2dec('A5A50000')), true, false, uint8(0), false, false);
assert(win == uint32(hex2dec('A5A50000')), 'Word 1: top window mismatch');
assert(avail == uint8(32), 'Word 1: expected avail_out = 32');
assert(ready == true, 'Word 1: expected tready_out = true when pre-update avail == 32');
assert(eos == false, 'Word 1: unexpected end_of_stream');

% 3. Push Word 2 (0x12345678): avail becomes 64; registered ready is true during accept
[win, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(hex2dec('12345678')), true, false, uint8(0), false, false);
assert(win == uint32(hex2dec('A5A50000')), 'Word 2: word 1 should remain in top 32 bits');
assert(avail == uint8(64), 'Word 2: expected avail_out = 64');
assert(ready == true, 'Word 2: expected registered tready_out = true during accept');
assert(eos == false, 'Word 2: unexpected end_of_stream');

% 4. Next call with avail == 64: tready_out is now false
[win, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(hex2dec('FFFFFFFF')), true, false, uint8(0), false, false);
assert(ready == false, 'Hold while avail==64: expected tready_out = false');
assert(avail == uint8(64), 'Hold while avail==64: expected avail_out = 64');
assert(win == uint32(hex2dec('A5A50000')), 'Hold while avail==64: window should be unchanged');
assert(eos == false, 'Hold while avail==64: unexpected end_of_stream');

% 5. Consume 8 bits without inserting a new word
[win, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(0), false, false, uint8(8), true, false);
assert(ready == false, 'Consume 8 from 64: pre-update avail was 64 so ready is false');
assert(avail == uint8(56), 'Consume 8: expected avail_out = 56');
assert(win == uint32(hex2dec('A5000012')), 'Consume 8: shifted window mismatch');
assert(eos == false, 'Consume 8: unexpected end_of_stream');

% 6. Final word with tlast_in=true while avail <= 32
reset_dut();
[win, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(hex2dec('DEADBEEF')), true, true, uint8(0), false, false);
assert(win == uint32(hex2dec('DEADBEEF')), 'Last word: window mismatch');
assert(avail == uint8(32), 'Last word: avail should be 32');
assert(ready == true, 'Last word: pre-update eof was false so ready is true on accept');
assert(eos == false, 'Last word: end_of_stream should be false until avail == 0');

% Subsequent cycle after tlast latched: tready_out is now false
[~, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(hex2dec('CAFEBABE')), true, false, uint8(16), true, false);
assert(ready == false, 'Post-tlast: tready_out should be false once eof_latched');
assert(avail == uint8(16), 'Drain 1: expected avail_out = 16');
assert(eos == false, 'Drain 1: end_of_stream should remain false while avail > 0');

% Consume remaining 16 bits -> avail == 0 and end_of_stream == true
[~, avail, ready, eos] = bit_feeder_stage1( ...
    uint32(0), false, false, uint8(16), true, false);
assert(avail == uint8(0), 'Drain 2: expected avail_out = 0');
assert(ready == false, 'Drain 2: tready_out should remain false once EOF latched');
assert(eos == true, 'Drain 2: expected end_of_stream = true');

disp('tb_bit_feeder_stage1 PASSED');
end

function reset_dut()
clear bit_feeder_stage1;
bit_feeder_stage1(uint32(0), false, false, uint8(0), false, true);
end
