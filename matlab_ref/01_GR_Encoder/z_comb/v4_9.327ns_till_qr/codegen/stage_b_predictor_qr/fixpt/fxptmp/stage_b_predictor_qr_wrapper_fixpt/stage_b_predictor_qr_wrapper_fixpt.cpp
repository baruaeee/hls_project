#include "stage_b_predictor_qr_wrapper_fixpt.h"
#include "rt_nonfinite.h"
#include "stage_b_predictor_qr_fixpt.h"
#include "stage_b_predictor_qr_fixpt_logger.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_data.h"
#include "mwmathutil.h"
#include "omp.h"

static emlrtRSInfo emlrtRSI{
    10, "stage_b_predictor_qr_wrapper_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v4_9.44ns_till_qr/codegen/stage_b_predictor_qr/"
    "fixpt/stage_b_predictor_qr_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    26, "stage_b_predictor_qr_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v4_9.44ns_till_qr/codegen/stage_b_predictor_qr/"
    "fixpt/stage_b_predictor_qr_fixpt.m"};

static emlrtRSInfo c_emlrtRSI{5,
                              "stage_b_predictor_qr_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

void stage_b_predictor_qr_wrapper_fixpt(const emlrtStack *sp, real_T x_in,
                                        boolean_T reset, real_T *residual,
                                        uint16_T *u_out, uint8_T *k_out,
                                        uint16_T *q_out, uint16_T *r_out,
                                        real_T *predicted, boolean_T *esc_out)
{
  static const uint16_T uv1[8]{8U, 16U, 32U, 64U, 128U, 256U, 512U, 1024U};
  static uint16_T u_hist[8];
  static uint16_T win_sum;
  static uint8_T lut_k[4096];
  emlrtStack b_st;
  emlrtStack st;
  real_T d;
  int32_T b;
  int32_T stage_b_predictor_qr_wrapper_fixpt_numThreads;
  int16_T b_x_in;
  int16_T predicted_out;
  int16_T residual_out;
  uint16_T uv[7];
  uint16_T b_xfi;
  uint16_T u;
  uint16_T u_sat;
  uint8_T b_value;
  uint8_T fmo_3;
  uint8_T xfi;
  boolean_T exitg1;
  boolean_T non_neg;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  d = muDoubleScalarFloor(x_in);
  if (muDoubleScalarIsNaN(d) || muDoubleScalarIsInf(d)) {
    d = 0.0;
  } else {
    d = muDoubleScalarRem(d, 2048.0);
  }
  if (static_cast<uint16_T>(static_cast<uint16_T>(static_cast<int16_T>(d)) &
                            1024) != 0) {
    b_x_in = static_cast<int16_T>(static_cast<int16_T>(d) | -1024);
  } else {
    b_x_in = static_cast<int16_T>(
        static_cast<uint16_T>(static_cast<int16_T>(d)) & 1023);
  }
  st.site = &emlrtRSI;
  residual_out = neuron_predictor(b_x_in, reset, predicted_out);
  non_neg = (residual_out >= 0);
  if (non_neg) {
    int16_T i;
    i = residual_out;
    if (residual_out < 0) {
      i = 0;
    }
    u = static_cast<uint16_T>(static_cast<uint32_T>(i) << 1);
  } else {
    int16_T i;
    i = static_cast<int16_T>(static_cast<int16_T>(-2 * residual_out) - 1);
    if (i < 0) {
      i = 0;
    }
    u = static_cast<uint16_T>(i);
  }
  b_st.site = &b_emlrtRSI;
  if (!initialized_not_empty || reset) {
    for (int32_T i1{0}; i1 < 8; i1++) {
      u_hist[i1] = 4U;
    }
    win_sum = 32U;
    emlrtEnterParallelRegion(&b_st, static_cast<boolean_T>(omp_in_parallel()));
    stage_b_predictor_qr_wrapper_fixpt_numThreads = emlrtAllocRegionTLSs(
        b_st.tls, static_cast<boolean_T>(omp_in_parallel()),
        omp_get_max_threads(), omp_get_num_procs());
#pragma omp parallel for num_threads(                                          \
        stage_b_predictor_qr_wrapper_fixpt_numThreads) private(b, exitg1)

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
    emlrtExitParallelRegion(&b_st, static_cast<boolean_T>(omp_in_parallel()));
    initialized_not_empty = true;
  }
  xfi = lut_k[win_sum];
  u_sat = static_cast<uint16_T>(u & 1023);
  b_xfi = u_hist[7];
  for (int32_T i1{0}; i1 < 7; i1++) {
    uv[i1] = u_hist[i1];
  }
  for (int32_T i1{0}; i1 < 7; i1++) {
    u_hist[i1 + 1] = uv[i1];
  }
  u_hist[0] = u_sat;
  win_sum = static_cast<uint16_T>(
      static_cast<uint16_T>((win_sum + u_sat) - b_xfi) & 4095);
  switch (xfi) {
  case 0:
    fmo_3 = static_cast<uint8_T>(u);
    b_value = 0U;
    break;
  case 1:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 14);
    b_value = static_cast<uint8_T>(u - (fmo_3 << 1));
    break;
  case 2:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 15);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(fmo_3 << 2)) & 4095);
    break;
  case 3:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 16);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(fmo_3 << 3)) & 8191);
    break;
  case 4:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 17);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(fmo_3 << 4)) & 16383);
    break;
  case 5:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 18);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(fmo_3 << 5)) & 32767);
    break;
  case 6:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 19);
    b_value = static_cast<uint8_T>(u - static_cast<uint32_T>(fmo_3 << 6));
    break;
  case 7:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 20);
    b_value =
        static_cast<uint8_T>((u - static_cast<uint32_T>(fmo_3 << 7)) & 131071U);
    break;
  default:
    fmo_3 = static_cast<uint8_T>((static_cast<uint32_T>(u) << 13) >> 21);
    b_value = static_cast<uint8_T>((u - (static_cast<uint32_T>(fmo_3) << 8)) &
                                   262143U);
    break;
  }
  non_neg = (fmo_3 >= 15);
  b_st.site = &c_emlrtRSI;
  coder::e_stage_b_predictor_qr_fixpt_lo(b_st, b_x_in, reset, residual_out, u,
                                         xfi, fmo_3, b_value, predicted_out,
                                         non_neg);
  *residual = residual_out;
  *u_out = u;
  *k_out = xfi;
  *q_out = fmo_3;
  *r_out = b_value;
  *predicted = predicted_out;
  *esc_out = non_neg;
}
