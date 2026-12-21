#pragma once

#include "rtwtypes.h"
#include "coder_array.h"
#include "emlrt.h"

struct struct1_T {
  coder::array<uint32_T, 2U> tdata_in;
  coder::array<boolean_T, 2U> tvalid_in;
  coder::array<boolean_T, 2U> tlast_in;
  coder::array<uint8_T, 2U> consume_bits;
  coder::array<boolean_T, 2U> consume_valid;
  coder::array<boolean_T, 2U> reset;
};

struct struct2_T {
  coder::array<uint32_T, 2U> msb_window_32;
  coder::array<uint8_T, 2U> avail_out;
  coder::array<boolean_T, 2U> tready_out;
  coder::array<boolean_T, 2U> end_of_stream;
};

struct struct0_T {
  struct1_T inputs;
  struct2_T outputs;
  real_T iterCount;
};
