#include "axi_golomb_rice_unpack_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_fixpt_logger.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    13, "axi_golomb_rice_unpack_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v3/codegen/axi_golomb_rice_unpack/fixpt/"
    "axi_golomb_rice_unpack_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "axi_golomb_rice_unpack_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void axi_golomb_rice_unpack_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset_rsvd, uint8_T *q_out,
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
  if (!bit_buf_not_empty || reset_rsvd) {
    bit_buf = 0UL;
    bit_buf_not_empty = true;
    avail_bits = 0U;
    saw_tlast = false;
  }
  q_out_out = 0U;
  r_out_out = 0U;
  u_esc_out_out = 0U;
  is_escape_out_out = false;
  valid_out_out = false;
  last_out_out = false;
  can_accept = (avail_bits <= 32);
  *tready_out = can_accept;
  if (tvalid_in && can_accept) {
    bit_buf |=
        static_cast<uint64_T>(tdata_in) << static_cast<uint32_T>(
            static_cast<uint8_T>(static_cast<uint8_T>(32 - avail_bits) & 63));
    avail_bits =
        static_cast<uint8_T>(static_cast<uint8_T>(avail_bits + 32) & 127);
    saw_tlast = (tlast_in || saw_tlast);
  }
  if (avail_bits > 0) {
    uint16_T top15;
    uint8_T max_scan;
    boolean_T found_one;
    if (avail_bits > 15) {
      max_scan = 15U;
    } else {
      max_scan = static_cast<uint8_T>(avail_bits & 15U);
    }
    top15 = static_cast<uint16_T>(bit_buf >> 49 & 32767UL);
    found_one = false;
    if ((top15 & 16384U) != 0U) {
      max_scan = 0U;
      found_one = true;
    } else if ((max_scan >= 2) && ((top15 & 8192U) != 0U)) {
      max_scan = 1U;
      found_one = true;
    } else if ((max_scan >= 3) && ((top15 & 4096U) != 0U)) {
      max_scan = 2U;
      found_one = true;
    } else if ((max_scan >= 4) && ((top15 & 2048U) != 0U)) {
      max_scan = 3U;
      found_one = true;
    } else if ((max_scan >= 5) && ((top15 & 1024U) != 0U)) {
      max_scan = 4U;
      found_one = true;
    } else if ((max_scan >= 6) && ((top15 & 512U) != 0U)) {
      max_scan = 5U;
      found_one = true;
    } else if ((max_scan >= 7) && ((top15 & 256U) != 0U)) {
      max_scan = 6U;
      found_one = true;
    } else if ((max_scan >= 8) && ((top15 & 128U) != 0U)) {
      max_scan = 7U;
      found_one = true;
    } else if ((max_scan >= 9) && ((top15 & 64U) != 0U)) {
      max_scan = 8U;
      found_one = true;
    } else if ((max_scan >= 10) && ((top15 & 32U) != 0U)) {
      max_scan = 9U;
      found_one = true;
    } else if ((max_scan >= 11) && ((top15 & 16U) != 0U)) {
      max_scan = 10U;
      found_one = true;
    } else if ((max_scan >= 12) && ((top15 & 8U) != 0U)) {
      max_scan = 11U;
      found_one = true;
    } else if ((max_scan >= 13) && ((top15 & 4U) != 0U)) {
      max_scan = 12U;
      found_one = true;
    } else if ((max_scan >= 14) && ((top15 & 2U) != 0U)) {
      max_scan = 13U;
      found_one = true;
    } else if ((max_scan >= 15) && ((top15 & 1U) != 0U)) {
      max_scan = 14U;
      found_one = true;
    }
    if ((max_scan == 15) && !found_one) {
      if ((avail_bits >= 27) && ((bit_buf >> 48 & 1UL) != 0UL)) {
        q_out_out = 15U;
        u_esc_out_out = static_cast<uint16_T>(
            static_cast<uint32_T>(bit_buf >> 37 & 2047UL) & 1023U);
        is_escape_out_out = true;
        valid_out_out = true;
        bit_buf <<= 27;
        avail_bits = static_cast<uint8_T>((avail_bits - 27U) & 127U);
      }
    } else if (found_one) {
      uint8_T req_bits;
      req_bits =
          static_cast<uint8_T>((static_cast<uint32_T>(max_scan) + b_k_in) + 1U);
      if (avail_bits >= req_bits) {
        if (b_k_in > 0) {
          r_out_out =
              static_cast<uint8_T>(bit_buf >> -((req_bits - 64) | -64) &
                                   static_cast<uint8_T>((1UL << b_k_in) - 1UL));
        }
        q_out_out = max_scan;
        valid_out_out = true;
        bit_buf <<= req_bits;
        avail_bits = static_cast<uint8_T>(
            static_cast<uint8_T>(avail_bits - req_bits) & 127);
      }
    }
  }
  if (saw_tlast && !valid_out_out &&
      ((avail_bits < 1) ||
       (((bit_buf >> 63 & 1UL) != 0UL) && (avail_bits < b_k_in + 1U)))) {
    last_out_out = true;
    saw_tlast = false;
  }
  avail_bits = static_cast<uint8_T>(avail_bits & 63);
  b_st.site = &b_emlrtRSI;
  coder::f_axi_golomb_rice_unpack_fixpt_(
      b_st, tdata_in, tvalid_in, tlast_in, b_k_in, reset_rsvd, q_out_out,
      r_out_out, u_esc_out_out, is_escape_out_out, valid_out_out, last_out_out,
      can_accept);
  *q_out = q_out_out;
  *r_out = r_out_out;
  *u_esc_out = u_esc_out_out;
  *is_escape_out = is_escape_out_out;
  *valid_out = valid_out_out;
  *last_out = last_out_out;
}
