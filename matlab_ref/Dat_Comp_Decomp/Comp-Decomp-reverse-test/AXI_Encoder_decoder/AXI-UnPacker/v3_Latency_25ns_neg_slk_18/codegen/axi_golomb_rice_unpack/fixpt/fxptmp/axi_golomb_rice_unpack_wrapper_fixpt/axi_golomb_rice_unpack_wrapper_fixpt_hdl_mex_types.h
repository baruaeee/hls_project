#pragma once

#include "rtwtypes.h"
#include "coder_array.h"
#include "emlrt.h"

struct struct1_T {
  coder::array<uint32_T, 2U> tdata_in;
  coder::array<boolean_T, 2U> tvalid_in;
  coder::array<boolean_T, 2U> tlast_in;
  coder::array<uint8_T, 2U> k_in;
  coder::array<boolean_T, 2U> reset_rsvd;
};

struct struct2_T {
  coder::array<uint8_T, 2U> q_out;
  coder::array<uint8_T, 2U> r_out;
  coder::array<uint16_T, 2U> u_esc_out;
  coder::array<boolean_T, 2U> is_escape_out;
  coder::array<boolean_T, 2U> valid_out;
  coder::array<boolean_T, 2U> last_out;
  coder::array<boolean_T, 2U> tready_out;
};

struct struct0_T {
  struct1_T inputs;
  struct2_T outputs;
  real_T iterCount;
};
