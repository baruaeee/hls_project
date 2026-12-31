#include "golomb_rice_encoder_wrapper_fixpt.h"
#include "golomb_rice_encoder_fixpt.h"
#include "golomb_rice_encoder_fixpt_logger.h"
#include "golomb_rice_encoder_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"
#include "mwmathutil.h"
#include "omp.h"

static emlrtRSInfo emlrtRSI{
    11, "golomb_rice_encoder_wrapper_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/fixpt/"
    "golomb_rice_encoder_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    20, "golomb_rice_encoder_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/fixpt/"
    "golomb_rice_encoder_fixpt.m"};

static emlrtRSInfo c_emlrtRSI{
    31, "golomb_rice_encoder_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/fixpt/"
    "golomb_rice_encoder_fixpt.m"};

static emlrtRSInfo d_emlrtRSI{
    58, "stage_b_predictor_qr",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/fixpt/"
    "golomb_rice_encoder_fixpt.m"};

static emlrtRSInfo e_emlrtRSI{5,
                              "golomb_rice_encoder_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

static emlrtBCInfo emlrtBCI{
    1,
    4096,
    501,
    20,
    "lut_k",
    "calc_rice_k",
    "/MATLAB "
    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/fixpt/"
    "golomb_rice_encoder_fixpt.m",
    0};

void golomb_rice_encoder_wrapper_fixpt(
    const emlrtStack *sp, real_T x_in, boolean_T tlast_in, boolean_T reset,
    uint32_T *tdata_out, boolean_T *tvalid_out, boolean_T *tlast_out,
    real_T *residual, uint16_T *u_out, uint8_T *k_out, uint16_T *q_out,
    uint16_T *r_out, real_T *predicted, boolean_T *esc_out)
{
  static uint32_T buf_hi;
  static uint32_T flush_word;
  static const uint16_T uv1[8]{8U, 16U, 32U, 64U, 128U, 256U, 512U, 1024U};
  static uint16_T u_hist[8];
  static uint16_T win_sum;
  static uint8_T lut_k[4096];
  static uint8_T bit_count;
  static boolean_T flush_pending;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack st;
  real_T d;
  int32_T b;
  int32_T golomb_rice_encoder_wrapper_fixpt_numThreads;
  int32_T kin;
  uint32_T code_val;
  uint32_T hi_fit_shl;
  uint32_T lo_ovf_shl;
  uint32_T tdata_out_out;
  uint32_T var1;
  int16_T b_x_in;
  int16_T fmo_1;
  int16_T predicted_out;
  uint16_T uv[7];
  uint16_T b_xfi;
  uint16_T u;
  uint8_T b_value;
  uint8_T fmo_3;
  uint8_T spill_cnt;
  uint8_T xfi;
  boolean_T exitg1;
  boolean_T fmo_10;
  boolean_T fmo_9;
  boolean_T non_neg;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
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
  b_st.site = &b_emlrtRSI;
  fmo_1 = neuron_predictor(b_x_in, reset, predicted_out);
  non_neg = (fmo_1 >= 0);
  if (non_neg) {
    int16_T i;
    i = fmo_1;
    if (fmo_1 < 0) {
      i = 0;
    }
    u = static_cast<uint16_T>(static_cast<uint32_T>(i) << 1);
  } else {
    int16_T i;
    i = static_cast<int16_T>(static_cast<int16_T>(-2 * fmo_1) - 1);
    if (i < 0) {
      i = 0;
    }
    u = static_cast<uint16_T>(i);
  }
  c_st.site = &d_emlrtRSI;
  if (!initialized_not_empty || reset) {
    for (int32_T i1{0}; i1 < 8; i1++) {
      u_hist[i1] = 4U;
    }
    win_sum = 32U;
    emlrtEnterParallelRegion(&c_st, static_cast<boolean_T>(omp_in_parallel()));
    golomb_rice_encoder_wrapper_fixpt_numThreads = emlrtAllocRegionTLSs(
        c_st.tls, static_cast<boolean_T>(omp_in_parallel()),
        omp_get_max_threads(), omp_get_num_procs());
#pragma omp parallel for num_threads(                                          \
        golomb_rice_encoder_wrapper_fixpt_numThreads) private(b, exitg1)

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
    emlrtExitParallelRegion(&c_st, static_cast<boolean_T>(omp_in_parallel()));
    initialized_not_empty = true;
  }
  if (win_sum + 1 > 4096) {
    emlrtDynamicBoundsCheckR2012b(win_sum + 1, 1, 4096, &emlrtBCI, &c_st);
  }
  xfi = lut_k[win_sum];
  b_xfi = u_hist[7];
  for (int32_T i1{0}; i1 < 7; i1++) {
    uv[i1] = u_hist[i1];
  }
  for (int32_T i1{0}; i1 < 7; i1++) {
    u_hist[i1 + 1] = uv[i1];
  }
  u_hist[0] = u;
  win_sum = static_cast<uint16_T>(static_cast<uint16_T>((win_sum + u) - b_xfi) &
                                  8191);
  if (win_sum > 4095) {
    win_sum = 4095U;
  }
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
  *esc_out = non_neg;
  b_st.site = &c_emlrtRSI;
  if (!buf_hi_not_empty || reset) {
    buf_hi = 0U;
    buf_hi_not_empty = true;
    bit_count = 0U;
    flush_pending = false;
    flush_word = 0U;
  }
  if (fmo_3 < 15) {
    code_val = 1U << static_cast<uint32_T>(xfi) | b_value;
    spill_cnt = static_cast<uint8_T>(
        static_cast<uint8_T>((static_cast<uint32_T>(fmo_3) + xfi) + 1U) & 31);
  } else {
    code_val = u | 2048U;
    spill_cnt = 27U;
  }
  bit_count = static_cast<uint8_T>(bit_count + spill_cnt);
  hi_fit_shl =
      static_cast<uint16_T>(static_cast<uint16_T>(32U - bit_count) & 31);
  if (hi_fit_shl == 0U) {
    hi_fit_shl = code_val;
  } else {
    hi_fit_shl = code_val << static_cast<int32_T>(hi_fit_shl);
  }
  spill_cnt = static_cast<uint8_T>(
      static_cast<uint16_T>(static_cast<uint16_T>(bit_count - 32U) & 31) & 15U);
  if (-spill_cnt == 0) {
    var1 = code_val;
  } else {
    var1 = code_val >> spill_cnt;
  }
  kin = static_cast<int32_T>((32U - spill_cnt) & 31U);
  if (kin == 0) {
    lo_ovf_shl = code_val;
  } else {
    lo_ovf_shl = code_val << kin;
  }
  tdata_out_out = 0U;
  fmo_9 = false;
  fmo_10 = false;
  if (flush_pending) {
    tdata_out_out = flush_word;
    fmo_9 = true;
    fmo_10 = true;
    buf_hi = 0U;
    bit_count = 0U;
    flush_pending = false;
    flush_word = 0U;
  } else if (bit_count < 32) {
    buf_hi |= hi_fit_shl;
    if (tlast_in) {
      tdata_out_out = buf_hi;
      fmo_9 = true;
      fmo_10 = true;
      buf_hi = 0U;
      bit_count = 0U;
    }
  } else if (bit_count == 32) {
    tdata_out_out = buf_hi | code_val;
    fmo_9 = true;
    fmo_10 = tlast_in;
    buf_hi = 0U;
    bit_count = 0U;
  } else {
    tdata_out_out =
        buf_hi | static_cast<uint16_T>(static_cast<uint16_T>(var1) & 511);
    fmo_9 = true;
    buf_hi = 0U;
    bit_count = 0U;
    if (tlast_in) {
      flush_pending = true;
      flush_word = lo_ovf_shl;
    } else {
      buf_hi = lo_ovf_shl;
      bit_count = spill_cnt;
    }
  }
  *tvalid_out = fmo_9;
  *tlast_out = fmo_10;
  b_st.site = &e_emlrtRSI;
  coder::e_golomb_rice_encoder_fixpt_log(
      b_st, b_x_in, tlast_in, reset, tdata_out_out, fmo_9, fmo_10, fmo_1, u,
      xfi, fmo_3, b_value, predicted_out, non_neg);
  *tdata_out = tdata_out_out;
  *residual = fmo_1;
  *u_out = u;
  *k_out = xfi;
  *q_out = fmo_3;
  *r_out = b_value;
  *predicted = predicted_out;
}
