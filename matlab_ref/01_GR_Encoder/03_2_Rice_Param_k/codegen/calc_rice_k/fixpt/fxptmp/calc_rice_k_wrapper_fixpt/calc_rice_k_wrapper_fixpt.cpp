#include "calc_rice_k_wrapper_fixpt.h"
#include "calc_rice_k_fixpt_logger.h"
#include "calc_rice_k_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"
#include "omp.h"

static emlrtRSInfo emlrtRSI{10, "calc_rice_k_wrapper_fixpt",
                            "/MATLAB "
                            "Drive/01_GR_Encoder/03_2_Rice_Param_k/codegen/"
                            "calc_rice_k/fixpt/calc_rice_k_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5, "calc_rice_k_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

uint8_T calc_rice_k_wrapper_fixpt(const emlrtStack *sp, uint16_T u_in,
                                  boolean_T reset)
{
  static const uint16_T uv1[8]{8U, 16U, 32U, 64U, 128U, 256U, 512U, 1024U};
  static uint16_T u_hist[8];
  static uint16_T win_sum;
  static uint8_T lut_k[4096];
  emlrtStack b_st;
  emlrtStack st;
  int32_T b;
  int32_T calc_rice_k_wrapper_fixpt_numThreads;
  uint16_T uv[7];
  uint16_T b_u_in;
  uint16_T xfi;
  uint8_T k;
  boolean_T exitg1;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_u_in = static_cast<uint16_T>(u_in & 2047);
  st.site = &emlrtRSI;
  if (!initialized_not_empty || reset) {
    for (int32_T i{0}; i < 8; i++) {
      u_hist[i] = 4U;
    }
    win_sum = 32U;
    emlrtEnterParallelRegion(&st, static_cast<boolean_T>(omp_in_parallel()));
    calc_rice_k_wrapper_fixpt_numThreads =
        emlrtAllocRegionTLSs(st.tls, static_cast<boolean_T>(omp_in_parallel()),
                             omp_get_max_threads(), omp_get_num_procs());
#pragma omp parallel for num_threads(                                          \
        calc_rice_k_wrapper_fixpt_numThreads) private(b, exitg1)

    for (int32_T s = 0; s < 4096; s++) {
      lut_k[s] = 8U;
      b = 0;
      exitg1 = false;
      while (!exitg1 && (b < 8)) {
        if (s < uv1[b]) {
          lut_k[s] = static_cast<uint8_T>(b);
          exitg1 = true;
        } else {
          b++;
        }
      }
    }
    emlrtExitParallelRegion(&st, static_cast<boolean_T>(omp_in_parallel()));
    initialized_not_empty = true;
  }
  k = lut_k[win_sum];
  xfi = u_hist[7];
  for (int32_T i{0}; i < 7; i++) {
    uv[i] = u_hist[i];
  }
  for (int32_T i{0}; i < 7; i++) {
    u_hist[i + 1] = uv[i];
  }
  u_hist[0] = b_u_in;
  win_sum = static_cast<uint16_T>(
      static_cast<uint16_T>((win_sum + b_u_in) - xfi) & 4095);
  b_st.site = &b_emlrtRSI;
  coder::b_calc_rice_k_fixpt_logger(b_st, b_u_in, reset, k);
  return k;
}
