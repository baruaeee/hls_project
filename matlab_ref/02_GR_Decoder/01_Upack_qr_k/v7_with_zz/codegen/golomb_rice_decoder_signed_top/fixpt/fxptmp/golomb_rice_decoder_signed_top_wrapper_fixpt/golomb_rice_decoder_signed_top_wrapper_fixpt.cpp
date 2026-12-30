#include "golomb_rice_decoder_signed_top_wrapper_fixpt.h"
#include "golomb_rice_decoder_signed_top_fixpt_logger.h"
#include "golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    12, "golomb_rice_decoder_signed_top_wrapper_fixpt",
    "/MATLAB "
    "Drive/02_GR_Decoder/01_Upack_qr_k/v7_with_zz/codegen/"
    "golomb_rice_decoder_signed_top/fixpt/golomb_rice_decoder_signed_top"
    "_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "golomb_rice_decoder_signed_top_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void golomb_rice_decoder_signed_top_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, boolean_T reset, int16_T *e_rec, boolean_T *e_valid,
    boolean_T *tready_out, boolean_T *saw_tlast)
{
  static uint64_T bit_buf;
  static uint16_T u_hist[8];
  static uint16_T r_shift;
  static uint16_T u_rec_q;
  static uint16_T win_sum;
  static uint8_T avail_bits;
  static uint8_T bit_idx;
  static uint8_T k_latch;
  static uint8_T q_cnt;
  static uint8_T state;
  static boolean_T last_flag;
  static boolean_T last_q;
  static boolean_T u_valid_q;
  emlrtStack b_st;
  emlrtStack st;
  int32_T b_iter;
  int16_T e_rec_out;
  uint16_T avg_u;
  uint8_T avail_n;
  uint8_T k_in;
  boolean_T can_accept;
  boolean_T e_valid_out;
  boolean_T fmo_2;
  boolean_T saw_tlast_out;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  st.site = &emlrtRSI;
  if (!u_rec_q_not_empty || reset) {
    u_rec_q = 0U;
    u_rec_q_not_empty = true;
    u_valid_q = false;
    last_q = false;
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
        4095);
  }
  *tready_out = can_accept;
  if (u_valid_q) {
    e_rec_out = static_cast<int16_T>(
        static_cast<int32_T>(static_cast<uint32_T>(u_rec_q >> 1) & 511U) ^
        -static_cast<int32_T>(u_rec_q & 1U));
    if (static_cast<uint16_T>(static_cast<uint16_T>(e_rec_out) & 1024) != 0) {
      e_rec_out = static_cast<int16_T>(e_rec_out | -1024);
    } else {
      e_rec_out = static_cast<int16_T>(static_cast<uint16_T>(e_rec_out) & 1023);
    }
    e_valid_out = true;
  } else {
    e_rec_out = 0;
    e_valid_out = false;
  }
  saw_tlast_out = last_q;
  if (reset) {
    u_rec_q = 0U;
    u_valid_q = false;
    last_q = false;
  } else {
    u_rec_q = avg_u;
    u_valid_q = fmo_2;
    last_q = last_flag;
  }
  b_st.site = &b_emlrtRSI;
  coder::h_golomb_rice_decoder_signed_to(b_st, tdata_in, tvalid_in, tlast_in,
                                         reset, e_rec_out, e_valid_out,
                                         can_accept, saw_tlast_out);
  *e_rec = e_rec_out;
  *e_valid = e_valid_out;
  *saw_tlast = saw_tlast_out;
}
