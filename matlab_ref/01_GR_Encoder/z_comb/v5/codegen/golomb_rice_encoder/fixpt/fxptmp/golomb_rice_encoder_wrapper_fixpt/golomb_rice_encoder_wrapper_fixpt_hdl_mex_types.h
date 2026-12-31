#pragma once

#include "rtwtypes.h"
#include "coder_array.h"
#include "emlrt.h"
#define MAX_THREADS omp_get_max_threads()

struct struct1_T {
  coder::array<int16_T, 2U> x_in;
  coder::array<boolean_T, 2U> tlast_in;
  coder::array<boolean_T, 2U> reset;
};

struct struct2_T {
  coder::array<uint32_T, 2U> tdata_out;
  coder::array<boolean_T, 2U> tvalid_out;
  coder::array<boolean_T, 2U> tlast_out;
  coder::array<int16_T, 2U> residual;
  coder::array<uint16_T, 2U> u_out;
  coder::array<uint8_T, 2U> k_out;
  coder::array<uint8_T, 2U> q_out;
  coder::array<uint8_T, 2U> r_out;
  coder::array<int16_T, 2U> predicted;
  coder::array<boolean_T, 2U> esc_out;
};

struct struct0_T {
  struct1_T inputs;
  struct2_T outputs;
  real_T iterCount;
};
