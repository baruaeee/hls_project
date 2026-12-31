#include "stage_b_predictor_qr_wrapper_fixpt.h"
#include "rt_nonfinite.h"
#include "stage_b_predictor_qr_fixpt.h"
#include "stage_b_predictor_qr_fixpt_logger.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_data.h"
#include "mwmathutil.h"

static emlrtRSInfo emlrtRSI{
    10, "stage_b_predictor_qr_wrapper_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v1/codegen/stage_b_predictor_qr/fixpt/"
    "stage_b_predictor_qr_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5,
                              "stage_b_predictor_qr_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

void stage_b_predictor_qr_wrapper_fixpt(const emlrtStack *sp, real_T x_in,
                                        boolean_T reset, real_T *residual,
                                        uint16_T *u_out, uint8_T *k_out,
                                        uint8_T *q_out, uint16_T *r_out,
                                        real_T *predicted)
{
  static uint16_T u_hist[8];
  static uint16_T win_sum;
  emlrtStack b_st;
  emlrtStack st;
  real_T d;
  int16_T b_x_in;
  int16_T predicted_out;
  int16_T residual_out;
  uint16_T avg_u;
  uint16_T u;
  uint8_T b_value;
  uint8_T q_out_out;
  uint8_T xfi;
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
  if (!u_hist_not_empty || reset) {
    for (int32_T b_i{0}; b_i < 8; b_i++) {
      u_hist[b_i] = 4U;
    }
    u_hist_not_empty = true;
    win_sum = 32U;
  }
  avg_u = static_cast<uint16_T>((static_cast<uint32_T>(win_sum) << 13) >> 16);
  if (avg_u >= 256) {
    xfi = 8U;
  } else if (avg_u >= 128) {
    xfi = 7U;
  } else if (avg_u >= 64) {
    xfi = 6U;
  } else if (avg_u >= 32) {
    xfi = 5U;
  } else if (avg_u >= 16) {
    xfi = 4U;
  } else if (avg_u >= 8) {
    xfi = 3U;
  } else if (avg_u >= 4) {
    xfi = 2U;
  } else {
    xfi = (avg_u >= 2);
  }
  win_sum = static_cast<uint16_T>(
      static_cast<uint16_T>(static_cast<uint16_T>(win_sum + u) - u_hist[7]) &
      4095);
  for (int32_T b_i{6}; b_i >= 0; b_i--) {
    u_hist[b_i + 1] = u_hist[b_i];
  }
  u_hist[0] = u;
  switch (xfi) {
  case 0:
    avg_u = static_cast<uint16_T>(u & 511);
    b_value = 0U;
    break;
  case 1:
    avg_u =
        static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 14 & 511U);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(avg_u << 1)) & 4095);
    break;
  case 2:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 15);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(avg_u << 2)) & 8191);
    break;
  case 3:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 16);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(avg_u << 3)) & 16383);
    break;
  case 4:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 17);
    b_value = static_cast<uint8_T>(
        static_cast<uint16_T>(u - static_cast<uint32_T>(avg_u << 4)) & 32767);
    break;
  case 5:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 18);
    b_value = static_cast<uint8_T>(u - static_cast<uint32_T>(avg_u << 5));
    break;
  case 6:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 19);
    b_value =
        static_cast<uint8_T>((u - static_cast<uint32_T>(avg_u << 6)) & 131071U);
    break;
  case 7:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 20);
    b_value = static_cast<uint8_T>((u - (static_cast<uint32_T>(avg_u) << 7)) &
                                   262143U);
    break;
  default:
    avg_u = static_cast<uint16_T>((static_cast<uint32_T>(u) << 13) >> 21);
    b_value = static_cast<uint8_T>((u - (static_cast<uint32_T>(avg_u) << 8)) &
                                   524287U);
    break;
  }
  if (avg_u > 255) {
    q_out_out = MAX_uint8_T;
  } else {
    q_out_out = static_cast<uint8_T>(avg_u);
  }
  b_st.site = &b_emlrtRSI;
  coder::e_stage_b_predictor_qr_fixpt_lo(b_st, b_x_in, reset, residual_out, u,
                                         xfi, q_out_out, b_value,
                                         predicted_out);
  *residual = residual_out;
  *u_out = u;
  *k_out = xfi;
  *q_out = q_out_out;
  *r_out = b_value;
  *predicted = predicted_out;
}
