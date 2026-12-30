#include "full_decoder_with_neuron_top_wrapper_fixpt.h"
#include "full_decoder_with_neuron_top_fixpt.h"
#include "full_decoder_with_neuron_top_fixpt_logger.h"
#include "full_decoder_with_neuron_top_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"
#include "mwmathutil.h"

static emlrtRSInfo emlrtRSI{
    13, "full_decoder_with_neuron_top_wrapper_fixpt",
    "/MATLAB "
    "Drive/02_GR_Decoder/01_Upack_qr_k/v0_with_zz_neuron_decomp/codegen/"
    "full_decoder_with_neuron_top/fixpt/full_decoder_with_"
    "neuron_top_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "full_decoder_with_neuron_top_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void full_decoder_with_neuron_top_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, real_T pred_in, boolean_T reset, int16_T *x_rec_out,
    real_T *pred_out, boolean_T *x_valid, boolean_T *tready_out,
    boolean_T *saw_tlast_out)
{
  static uint64_T bit_buf;
  static int16_T e_q;
  static int16_T pred_q;
  static uint16_T u_hist[8];
  static uint16_T r_shift;
  static uint16_T u_rec_q;
  static uint16_T win_sum;
  static uint8_T avail_bits;
  static uint8_T bit_idx;
  static uint8_T k_latch;
  static uint8_T q_cnt;
  static uint8_T state;
  static boolean_T b_last_q;
  static boolean_T decomp_needs_reset;
  static boolean_T last_flag;
  static boolean_T last_q;
  static boolean_T saw_tlast_q;
  static boolean_T u_valid_q;
  static boolean_T vld_q;
  emlrtStack b_st;
  emlrtStack st;
  real_T d;
  int32_T b_iter;
  int16_T b_pred_in;
  int16_T b_xfi;
  int16_T pred_out_out;
  int16_T x_rec_out_out;
  uint16_T avg_u;
  uint8_T avail_n;
  uint8_T k_in;
  boolean_T b_fmo_2;
  boolean_T can_accept;
  boolean_T fmo_2;
  boolean_T fmo_4;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  d = muDoubleScalarFloor(pred_in);
  if (muDoubleScalarIsNaN(d) || muDoubleScalarIsInf(d)) {
    d = 0.0;
  } else {
    d = muDoubleScalarRem(d, 2048.0);
  }
  if (static_cast<uint16_T>(static_cast<uint16_T>(static_cast<int16_T>(d)) &
                            1024) != 0) {
    b_pred_in = static_cast<int16_T>(static_cast<int16_T>(d) | -1024);
  } else {
    b_pred_in = static_cast<int16_T>(
        static_cast<uint16_T>(static_cast<int16_T>(d)) & 1023);
  }
  st.site = &emlrtRSI;
  if (!e_q_not_empty || reset) {
    e_q = 0;
    e_q_not_empty = true;
    vld_q = false;
    last_q = false;
    pred_q = 0;
    saw_tlast_q = false;
    decomp_needs_reset = true;
  }
  if (!u_rec_q_not_empty || reset) {
    u_rec_q = 0U;
    u_rec_q_not_empty = true;
    u_valid_q = false;
    b_last_q = false;
  }
  if (!u_hist_not_empty || reset) {
    for (int32_T i{0}; i < 8; i++) {
      u_hist[i] = 4U;
    }
    u_hist_not_empty = true;
    win_sum = 32U;
  }
  avg_u = static_cast<uint16_T>(static_cast<uint32_T>(win_sum >> 3) & 511U);
  k_in = 0U;
  b_iter = 0;
  while (b_iter < 9) {
    if ((static_cast<uint32_T>(avg_u >> (8 - b_iter)) & 1U) != 0U) {
      k_in = static_cast<uint8_T>(8 - b_iter);
      break;
    } else {
      b_iter++;
    }
  }
  if (!bit_buf_not_empty || reset) {
    bit_buf = 0UL;
    bit_buf_not_empty = true;
    avail_bits = 0U;
    last_flag = false;
    state = 0U;
    q_cnt = 0U;
    r_shift = 0U;
    bit_idx = 0U;
    k_latch = 0U;
  }
  avail_n = avail_bits;
  avg_u = 0U;
  fmo_2 = false;
  if (avail_bits > 0) {
    uint8_T cur_bit;
    cur_bit = static_cast<uint8_T>(bit_buf >> 63 & 1UL);
    bit_buf <<= 1;
    avail_n = static_cast<uint8_T>((avail_bits - 1U) & 63U);
    if (state == 0) {
      if (cur_bit == 0) {
        if (q_cnt < 15) {
          q_cnt = static_cast<uint8_T>(static_cast<uint8_T>(q_cnt + 1) & 15);
        } else {
          q_cnt = 15U;
        }
      } else if (q_cnt >= 15) {
        state = 2U;
        bit_idx = 0U;
        r_shift = 0U;
      } else {
        k_latch = k_in;
        state = 1U;
        bit_idx = 0U;
        r_shift = 0U;
      }
    } else if (state == 1) {
      r_shift = static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(
              static_cast<uint16_T>(r_shift << 1) & 2047)) |
          cur_bit);
      if (bit_idx + 1U >= k_latch) {
        avg_u = static_cast<uint16_T>(
            static_cast<uint16_T>(static_cast<uint16_T>(q_cnt << k_latch) &
                                  2047) |
            r_shift);
        fmo_2 = true;
        q_cnt = 0U;
        state = 0U;
      } else {
        bit_idx = static_cast<uint8_T>(static_cast<uint8_T>(bit_idx + 1) & 15);
      }
    } else if (state == 2) {
      r_shift = static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(
              static_cast<uint16_T>(r_shift << 1) & 2047)) |
          cur_bit);
      if (bit_idx + 1U >= 11U) {
        avg_u = r_shift;
        fmo_2 = true;
        q_cnt = 0U;
        state = 0U;
      } else {
        bit_idx = static_cast<uint8_T>(bit_idx + 1);
      }
    }
  }
  if ((avail_bits <= 32) && !last_flag) {
    can_accept = true;
  } else {
    can_accept = false;
  }
  if (tvalid_in && can_accept) {
    bit_buf |=
        static_cast<uint64_T>(tdata_in) << static_cast<uint32_T>(
            static_cast<uint8_T>(static_cast<uint8_T>(32 - avail_n) & 63));
    avail_n = static_cast<uint8_T>(static_cast<uint8_T>(avail_n + 32) & 63);
    last_flag = (tlast_in || last_flag);
  }
  avail_bits = avail_n;
  if (fmo_2 && !reset) {
    uint16_T fmo_1[8];
    uint16_T xfi;
    xfi = u_hist[7];
    fmo_1[0] = static_cast<uint16_T>(avg_u & 1023);
    for (int32_T i{0}; i < 7; i++) {
      fmo_1[i + 1] = static_cast<uint16_T>(u_hist[i] & 1023);
    }
    for (int32_T i{0}; i < 8; i++) {
      u_hist[i] = fmo_1[i];
    }
    win_sum = static_cast<uint16_T>(
        static_cast<uint16_T>(
            ((static_cast<uint64_T>(win_sum) - xfi) & 8589934591UL) + avg_u) &
        16383);
  }
  if (u_valid_q) {
    b_xfi = static_cast<int16_T>(
        static_cast<int32_T>(static_cast<uint32_T>(u_rec_q >> 1) & 511U) ^
        -static_cast<int32_T>(u_rec_q & 1U));
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_xfi) & 8192) != 0) {
      b_xfi = static_cast<int16_T>(b_xfi | -8192);
    } else {
      b_xfi = static_cast<int16_T>(static_cast<uint16_T>(b_xfi) & 8191);
    }
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_xfi) & 1024) != 0) {
      b_xfi = static_cast<int16_T>(b_xfi | -1024);
    } else {
      b_xfi = static_cast<int16_T>(static_cast<uint16_T>(b_xfi) & 1023);
    }
    b_fmo_2 = true;
  } else {
    b_xfi = 0;
    b_fmo_2 = false;
  }
  fmo_4 = b_last_q;
  if (reset) {
    u_rec_q = 0U;
    u_valid_q = false;
    b_last_q = false;
  } else {
    u_rec_q = avg_u;
    u_valid_q = fmo_2;
    b_last_q = last_flag;
  }
  *tready_out = can_accept;
  x_rec_out_out = 0;
  pred_out_out = 0;
  fmo_2 = false;
  saw_tlast_q = (last_q || saw_tlast_q);
  if (vld_q) {
    x_rec_out_out = neuron_decompressor(e_q, static_cast<real_T>(pred_q),
                                        decomp_needs_reset, pred_out_out);
    decomp_needs_reset = false;
    fmo_2 = true;
  }
  e_q = b_xfi;
  vld_q = b_fmo_2;
  last_q = fmo_4;
  pred_q = b_pred_in;
  b_st.site = &b_emlrtRSI;
  coder::h_full_decoder_with_neuron_top_(
      b_st, tdata_in, tvalid_in, tlast_in, b_pred_in, reset, x_rec_out_out,
      pred_out_out, fmo_2, can_accept, saw_tlast_q);
  *x_rec_out = x_rec_out_out;
  *pred_out = pred_out_out;
  *x_valid = fmo_2;
  *saw_tlast_out = saw_tlast_q;
}
