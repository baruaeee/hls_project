#include "axi_golomb_rice_unpack_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_fixpt_logger.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    13, "axi_golomb_rice_unpack_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v0/codegen/axi_golomb_rice_unpack/fixpt/"
    "axi_golomb_rice_unpack_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "axi_golomb_rice_unpack_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void axi_golomb_rice_unpack_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset, uint8_T *q_out,
    uint8_T *r_out, uint16_T *u_esc_out, boolean_T *is_escape_out,
    boolean_T *valid_out, boolean_T *last_out, boolean_T *tready_out)
{
  static uint64_T bit_buf;
  static uint8_T avail_bits;
  static boolean_T saw_tlast;
  emlrtStack b_st;
  emlrtStack st;
  uint16_T u_esc_out_out;
  uint8_T b_k_in;
  uint8_T q_out_out;
  uint8_T r_out_out;
  boolean_T can_accept;
  boolean_T is_escape_out_out;
  boolean_T last_out_out;
  boolean_T valid_out_out;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_k_in = static_cast<uint8_T>(k_in & 15);
  st.site = &emlrtRSI;
  if (!bit_buf_not_empty || reset) {
    bit_buf = 0UL;
    bit_buf_not_empty = true;
    avail_bits = 0U;
    saw_tlast = false;
  }
  can_accept = (avail_bits <= 32);
  *tready_out = can_accept;
  q_out_out = 0U;
  r_out_out = 0U;
  u_esc_out_out = 0U;
  is_escape_out_out = false;
  valid_out_out = false;
  last_out_out = false;
  if (tvalid_in && can_accept) {
    bit_buf |=
        static_cast<uint64_T>(tdata_in) << static_cast<uint32_T>(
            static_cast<uint8_T>(static_cast<uint8_T>(32 - avail_bits) & 63));
    avail_bits =
        static_cast<uint8_T>(static_cast<uint8_T>(avail_bits + 32) & 127);
    saw_tlast = (tlast_in || saw_tlast);
  }
  if (avail_bits > 0) {
    int32_T i;
    uint8_T max_scan;
    uint8_T q_cnt;
    boolean_T found_one;
    q_cnt = 0U;
    found_one = false;
    if (avail_bits > 15) {
      i = 15;
    } else {
      i = avail_bits;
    }
    max_scan = static_cast<uint8_T>(static_cast<uint32_T>(i) & 15U);
    for (int32_T idx_iter{0}; idx_iter < 15; idx_iter++) {
      if ((idx_iter < max_scan) && !found_one) {
        if ((bit_buf >> (63 - idx_iter) & 1UL) == 0UL) {
          q_cnt = static_cast<uint8_T>((q_cnt + 1U) & 15U);
        } else {
          found_one = true;
        }
      }
    }
    if (q_cnt >= 15) {
      if ((avail_bits >= 27) && ((bit_buf >> 48 & 1UL) == 1UL)) {
        q_out_out = 15U;
        u_esc_out_out = static_cast<uint16_T>(
            static_cast<uint32_T>(bit_buf >> 37 & 2047UL) & 1023U);
        is_escape_out_out = true;
        valid_out_out = true;
        bit_buf <<= 27;
        avail_bits = static_cast<uint8_T>((avail_bits - 27U) & 127U);
      }
    } else if (found_one) {
      max_scan =
          static_cast<uint8_T>((static_cast<uint32_T>(q_cnt) + b_k_in) + 1U);
      if (avail_bits >= max_scan) {
        if (b_k_in > 0) {
          r_out_out = static_cast<uint8_T>(
              bit_buf >> (64 - max_scan) &
              static_cast<uint8_T>((1U << static_cast<uint32_T>(b_k_in)) - 1U));
        }
        q_out_out = q_cnt;
        valid_out_out = true;
        bit_buf <<= max_scan;
        avail_bits = static_cast<uint8_T>(
            static_cast<uint8_T>(avail_bits - max_scan) & 127);
      }
    }
  }
  if (saw_tlast && !valid_out_out &&
      ((avail_bits < 1) ||
       (((bit_buf >> 63 & 1UL) == 1UL) && (avail_bits < b_k_in + 1U)))) {
    last_out_out = true;
    saw_tlast = false;
  }
  avail_bits = static_cast<uint8_T>(avail_bits & 63);
  b_st.site = &b_emlrtRSI;
  coder::f_axi_golomb_rice_unpack_fixpt_(
      b_st, tdata_in, tvalid_in, tlast_in, b_k_in, reset, q_out_out, r_out_out,
      u_esc_out_out, is_escape_out_out, valid_out_out, last_out_out,
      can_accept);
  *q_out = q_out_out;
  *r_out = r_out_out;
  *u_esc_out = u_esc_out_out;
  *is_escape_out = is_escape_out_out;
  *valid_out = valid_out_out;
  *last_out = last_out_out;
}
