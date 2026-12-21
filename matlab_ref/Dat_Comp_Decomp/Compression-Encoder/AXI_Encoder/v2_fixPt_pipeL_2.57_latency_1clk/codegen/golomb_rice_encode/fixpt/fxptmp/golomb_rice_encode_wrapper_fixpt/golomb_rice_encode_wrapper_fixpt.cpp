#include "golomb_rice_encode_wrapper_fixpt.h"
#include "golomb_rice_encode_fixpt_logger.h"
#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    14, "golomb_rice_encode_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Encoder/v2/codegen/golomb_rice_encode/fixpt/"
    "golomb_rice_encode_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5, "golomb_rice_encode_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

void golomb_rice_encode_wrapper_fixpt(const emlrtStack *sp, uint8_T q_in,
                                      uint8_T r_in, uint8_T k_in, uint16_T u_in,
                                      boolean_T tlast_in, boolean_T reset,
                                      uint32_T *tdata_out,
                                      boolean_T *tvalid_out,
                                      boolean_T *tlast_out)
{
  static uint64_T bit_buf;
  static uint8_T bit_count;
  emlrtStack b_st;
  emlrtStack st;
  uint32_T tdata_out_out;
  uint16_T b_u_in;
  uint16_T xfi;
  uint8_T b_k_in;
  uint8_T b_q_in;
  uint8_T code_len;
  boolean_T tlast_out_out;
  boolean_T tvalid_out_out;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_q_in = static_cast<uint8_T>(q_in & 127);
  b_k_in = static_cast<uint8_T>(k_in & 15);
  b_u_in = static_cast<uint16_T>(u_in & 2047);
  st.site = &emlrtRSI;
  if (!bit_buf_not_empty || reset) {
    bit_buf = 0UL;
    bit_buf_not_empty = true;
    bit_count = 0U;
  }
  if (b_q_in < 15) {
    xfi = static_cast<uint16_T>((1U << static_cast<uint32_T>(b_k_in) | r_in) &
                                4095U);
    code_len =
        static_cast<uint8_T>((static_cast<uint32_T>(b_q_in) + b_k_in) + 1U);
  } else {
    xfi = static_cast<uint16_T>((b_u_in & 1023U) | 2048U);
    code_len = 27U;
  }
  bit_buf |=
      static_cast<uint64_T>(xfi) << static_cast<uint32_T>(static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(64U - bit_count)) -
          code_len));
  bit_count = static_cast<uint8_T>(bit_count + code_len);
  if (bit_count >= 32) {
    uint64_T u;
    u = bit_buf >> 32;
    if (u > 4294967295UL) {
      u = 4294967295UL;
    }
    tdata_out_out = static_cast<uint32_T>(u);
    tvalid_out_out = true;
    bit_buf <<= 32;
    bit_count = static_cast<uint8_T>((bit_count - 32U) & 31U);
    if (tlast_in && (bit_count == 0)) {
      tlast_out_out = true;
    } else {
      tlast_out_out = false;
    }
  } else if (tlast_in) {
    bit_buf >>= 32;
    if (bit_buf > 4294967295UL) {
      bit_buf = 4294967295UL;
    }
    tdata_out_out = static_cast<uint32_T>(bit_buf);
    tvalid_out_out = true;
    tlast_out_out = true;
    bit_buf = 0UL;
    bit_count = 0U;
  } else {
    tdata_out_out = 0U;
    tvalid_out_out = false;
    tlast_out_out = false;
  }
  b_st.site = &b_emlrtRSI;
  coder::b_golomb_rice_encode_fixpt_logg(b_st, b_q_in, r_in, b_k_in, b_u_in,
                                         tlast_in, reset, tdata_out_out,
                                         tvalid_out_out, tlast_out_out);
  *tdata_out = tdata_out_out;
  *tvalid_out = tvalid_out_out;
  *tlast_out = tlast_out_out;
}
