#include "golomb_rice_decoder_top_wrapper_fixpt.h"
#include "golomb_rice_decoder_top_fixpt_logger.h"
#include "golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    12, "golomb_rice_decoder_top_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "Dec_2_Unpacker_Calk_k/v3/codegen/golomb_rice_decoder_"
    "top/fixpt/golomb_rice_decoder_top_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "golomb_rice_decoder_top_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void golomb_rice_decoder_top_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, boolean_T reset, uint16_T *u_rec, boolean_T *u_valid,
    boolean_T *tready_out, boolean_T *saw_tlast)
{
  static uint64_T bit_buf;
  static uint16_T u_hist[8];
  static uint16_T r_shift;
  static uint16_T win_sum;
  static uint8_T avail_bits;
  static uint8_T bit_idx;
  static uint8_T k_latch;
  static uint8_T k_reg;
  static uint8_T q_cnt;
  static uint8_T state;
  static boolean_T last_flag;
  emlrtStack b_st;
  emlrtStack st;
  uint16_T var1;
  uint8_T avail_n;
  boolean_T can_accept;
  boolean_T fmo_2;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  st.site = &emlrtRSI;
  if (!u_hist_not_empty || reset) {
    for (int32_T i{0}; i < 8; i++) {
      u_hist[i] = 4U;
    }
    u_hist_not_empty = true;
    win_sum = 32U;
    k_reg = 2U;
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
  var1 = 0U;
  fmo_2 = false;
  if (avail_bits > 0) {
    uint8_T cur_bit;
    cur_bit = static_cast<uint8_T>(bit_buf >> 63 & 1UL);
    bit_buf <<= 1;
    avail_n = static_cast<uint8_T>((avail_bits - 1U) & 63U);
    if (state == 0) {
      if (cur_bit == 0) {
        q_cnt = static_cast<uint8_T>(static_cast<uint8_T>(q_cnt + 1) & 15);
      } else if (q_cnt >= 15) {
        state = 2U;
        bit_idx = 0U;
        r_shift = 0U;
      } else {
        k_latch = k_reg;
        state = 1U;
        bit_idx = 0U;
        r_shift = 0U;
      }
    } else if (state == 1) {
      r_shift = static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(
              static_cast<uint16_T>(r_shift << 1) & 1023)) |
          cur_bit);
      if (bit_idx + 1U >= k_latch) {
        var1 = static_cast<uint16_T>(
            static_cast<uint16_T>(static_cast<uint16_T>(q_cnt << k_latch) &
                                  1023) |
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
              static_cast<uint16_T>(r_shift << 1) & 1023)) |
          cur_bit);
      if (bit_idx + 1U >= 11U) {
        var1 = r_shift;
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
  *u_valid = fmo_2;
  *tready_out = can_accept;
  *saw_tlast = last_flag;
  if (fmo_2 && !reset) {
    uint16_T uv[8];
    uint16_T avg_u;
    win_sum = static_cast<uint16_T>(
        static_cast<uint16_T>(
            ((static_cast<uint64_T>(win_sum) + var1) - (u_hist[7] & 1023U)) &
            17179869183UL) &
        4095);
    for (int32_T i{0}; i < 8; i++) {
      uv[i] = static_cast<uint16_T>(u_hist[i] & 1023);
    }
    for (int32_T i{0}; i < 7; i++) {
      uv[7 - i] = static_cast<uint16_T>(u_hist[6 - i] & 1023);
    }
    uv[0] = var1;
    avg_u = static_cast<uint16_T>(win_sum >> 3);
    if (avg_u >= 64) {
      if (avg_u >= 128) {
        if (avg_u >= 256) {
          k_reg = 8U;
        } else {
          k_reg = 7U;
        }
      } else {
        k_reg = 6U;
      }
    } else if (avg_u >= 8) {
      if (avg_u >= 16) {
        if (avg_u >= 32) {
          k_reg = 5U;
        } else {
          k_reg = 4U;
        }
      } else {
        k_reg = 3U;
      }
    } else if (avg_u >= 2) {
      if (avg_u >= 4) {
        k_reg = 2U;
      } else {
        k_reg = 1U;
      }
    } else {
      k_reg = 0U;
    }
    for (int32_T i{0}; i < 8; i++) {
      u_hist[i] = uv[i];
    }
  }
  b_st.site = &b_emlrtRSI;
  coder::f_golomb_rice_decoder_top_fixpt(b_st, tdata_in, tvalid_in, tlast_in,
                                         reset, var1, fmo_2, can_accept,
                                         last_flag);
  *u_rec = var1;
}
