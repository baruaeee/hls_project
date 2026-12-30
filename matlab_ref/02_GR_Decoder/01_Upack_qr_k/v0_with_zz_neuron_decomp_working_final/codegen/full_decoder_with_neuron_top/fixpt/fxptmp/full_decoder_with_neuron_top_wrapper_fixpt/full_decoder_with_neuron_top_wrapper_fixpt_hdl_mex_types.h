#pragma once

#include "rtwtypes.h"
#include "coder_array.h"
#include "emlrt.h"

struct struct1_T {
  coder::array<uint32_T, 2U> tdata_in;
  coder::array<boolean_T, 2U> tvalid_in;
  coder::array<boolean_T, 2U> tlast_in;
  coder::array<int16_T, 2U> pred_in;
  coder::array<boolean_T, 2U> reset;
};

struct struct2_T {
  coder::array<int16_T, 2U> x_rec_out;
  coder::array<int16_T, 2U> pred_out;
  coder::array<boolean_T, 2U> x_valid;
  coder::array<boolean_T, 2U> tready_out;
  coder::array<boolean_T, 2U> saw_tlast_out;
};

struct struct0_T {
  struct1_T inputs;
  struct2_T outputs;
  real_T iterCount;
};
