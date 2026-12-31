#include "stage_b_predictor_qr_wrapper_fixpt.h"
#include "rt_nonfinite.h"
#include "stage_b_predictor_qr_fixpt.h"
#include "stage_b_predictor_qr_fixpt_logger.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_data.h"
#include "mwmathutil.h"

static emlrtRSInfo emlrtRSI{
    10, "stage_b_predictor_qr_wrapper_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v3_latency_50ns/codegen/stage_b_predictor_qr/"
    "fixpt/stage_b_predictor_qr_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5,
                              "stage_b_predictor_qr_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

void stage_b_predictor_qr_wrapper_fixpt(const emlrtStack *sp, real_T x_in,
                                        boolean_T reset, real_T *residual,
                                        uint16_T *u_out, uint8_T *k_out,
                                        uint8_T *q_out, uint16_T *r_out,
                                        boolean_T *escape_out,
                                        real_T *predicted)
{
  static uint16_T u_hist[8];
  static uint16_T win_sum;
  static uint8_T k_reg;
  emlrtStack b_st;
  emlrtStack st;
  real_T d;
  uint32_T u;
  int16_T b_x_in;
  int16_T predicted_out;
  int16_T residual_out;
  uint16_T avg_u;
  uint8_T b_xfi;
  uint8_T fmo_3;
  uint8_T k_adj;
  uint8_T r_mask;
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
    int32_T i1;
    i1 = residual_out;
    if (residual_out < 0) {
      i1 = 0;
    }
    u = static_cast<uint32_T>(i1) << 1;
  } else {
    int64_T i;
    i = -2L * residual_out - 1L;
    if (i < 0L) {
      i = 0L;
    }
    u = static_cast<uint32_T>(i);
  }
  if (!u_hist_not_empty || reset) {
    for (int32_T b_i{0}; b_i < 8; b_i++) {
      u_hist[b_i] = 4U;
    }
    u_hist_not_empty = true;
    win_sum = 32U;
    k_reg = 2U;
  }
  xfi = k_reg;
  avg_u = static_cast<uint16_T>(static_cast<uint32_T>(win_sum >> 3) & 511U);
  if (avg_u >= 256) {
    k_reg = 8U;
  } else if (avg_u >= 128) {
    k_reg = 7U;
  } else if (avg_u >= 64) {
    k_reg = 6U;
  } else if (avg_u >= 32) {
    k_reg = 5U;
  } else if (avg_u >= 16) {
    k_reg = 4U;
  } else if (avg_u >= 8) {
    k_reg = 3U;
  } else if (avg_u >= 4) {
    k_reg = 2U;
  } else {
    k_reg = (avg_u >= 2);
  }
  win_sum = static_cast<uint16_T>(
      static_cast<uint16_T>(
          static_cast<uint16_T>(win_sum + static_cast<uint16_T>(u)) -
          u_hist[7]) &
      16383);
  for (int32_T b_i{6}; b_i >= 0; b_i--) {
    u_hist[b_i + 1] = u_hist[b_i];
  }
  u_hist[0] = static_cast<uint16_T>(u);
  k_adj = xfi;
  for (int32_T b_i{0}; b_i < 4; b_i++) {
    switch (k_adj) {
    case 0U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) & 511);
      break;
    case 1U:
      avg_u = static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(u) >> 1) & 511U);
      break;
    case 2U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 2);
      break;
    case 3U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 3);
      break;
    case 4U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 4);
      break;
    case 5U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 5);
      break;
    case 6U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 6);
      break;
    case 7U:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 7);
      break;
    default:
      avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) >> 8);
      break;
    }
    if ((avg_u > 255) && (k_adj < 8)) {
      k_adj = static_cast<uint8_T>(k_adj + 1);
    }
  }
  switch (k_adj) {
  case 0:
    fmo_3 = static_cast<uint8_T>(u);
    b_xfi = 0U;
    break;
  case 1:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 14);
    b_xfi = static_cast<uint8_T>(
        static_cast<uint16_T>(static_cast<uint16_T>(u) -
                              static_cast<uint32_T>(fmo_3 << 1)) &
        4095);
    break;
  case 2:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 15);
    b_xfi = static_cast<uint8_T>(
        static_cast<uint16_T>(static_cast<uint16_T>(u) -
                              static_cast<uint32_T>(fmo_3 << 2)) &
        4095);
    break;
  case 3:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 16);
    b_xfi = static_cast<uint8_T>(
        static_cast<uint16_T>(static_cast<uint16_T>(u) -
                              static_cast<uint32_T>(fmo_3 << 3)) &
        8191);
    break;
  case 4:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 17);
    b_xfi = static_cast<uint8_T>(
        static_cast<uint16_T>(static_cast<uint16_T>(u) -
                              static_cast<uint32_T>(fmo_3 << 4)) &
        16383);
    break;
  case 5:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 18);
    b_xfi = static_cast<uint8_T>(
        static_cast<uint16_T>(static_cast<uint16_T>(u) -
                              static_cast<uint32_T>(fmo_3 << 5)) &
        32767);
    break;
  case 6:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 19);
    b_xfi = static_cast<uint8_T>(static_cast<uint16_T>(u) -
                                 static_cast<uint32_T>(fmo_3 << 6));
    break;
  case 7:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 20);
    b_xfi = static_cast<uint8_T>(
        (static_cast<uint16_T>(u) - static_cast<uint32_T>(fmo_3 << 7)) &
        131071U);
    break;
  default:
    fmo_3 = static_cast<uint8_T>(
        (static_cast<uint32_T>(static_cast<uint16_T>(u)) << 13) >> 21);
    b_xfi = static_cast<uint8_T>(
        (static_cast<uint16_T>(u) - (static_cast<uint32_T>(fmo_3) << 8)) &
        262143U);
    break;
  }
  non_neg = (fmo_3 >= 15);
  *escape_out = non_neg;
  switch (k_adj) {
  case 0U:
    r_mask = 0U;
    break;
  case 1U:
    r_mask = 1U;
    break;
  case 2U:
    r_mask = 3U;
    break;
  case 3U:
    r_mask = 7U;
    break;
  case 4U:
    r_mask = 15U;
    break;
  case 5U:
    r_mask = 31U;
    break;
  case 6U:
    r_mask = 63U;
    break;
  case 7U:
    r_mask = 127U;
    break;
  default:
    r_mask = MAX_uint8_T;
    break;
  }
  if ((k_adj == xfi) && (b_xfi <= r_mask)) {
    avg_u = b_xfi;
  } else {
    avg_u = static_cast<uint16_T>(static_cast<uint16_T>(u) & r_mask);
  }
  b_st.site = &b_emlrtRSI;
  coder::e_stage_b_predictor_qr_fixpt_lo(b_st, b_x_in, reset, residual_out,
                                         static_cast<uint16_T>(u), k_adj, fmo_3,
                                         avg_u, non_neg, predicted_out);
  *residual = residual_out;
  *u_out = static_cast<uint16_T>(u);
  *k_out = k_adj;
  *q_out = fmo_3;
  *r_out = avg_u;
  *predicted = predicted_out;
}
