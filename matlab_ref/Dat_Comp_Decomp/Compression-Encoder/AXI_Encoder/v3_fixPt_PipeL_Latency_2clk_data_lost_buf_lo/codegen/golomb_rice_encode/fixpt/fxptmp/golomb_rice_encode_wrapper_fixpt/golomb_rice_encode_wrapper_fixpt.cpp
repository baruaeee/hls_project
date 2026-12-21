#include "golomb_rice_encode_wrapper_fixpt.h"
#include "golomb_rice_encode_fixpt_logger.h"
#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    14, "golomb_rice_encode_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Encoder/v3/codegen/golomb_rice_encode/fixpt/"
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
  static uint32_T buf_hi;
  static uint8_T bit_count;
  emlrtStack b_st;
  emlrtStack st;
  uint32_T tdata_out_out;
  uint16_T b_u_in;
  uint16_T code_val;
  uint8_T b0;
  uint8_T b_k_in;
  uint8_T b_q_in;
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
  if (!buf_hi_not_empty || reset) {
    buf_hi = 0U;
    buf_hi_not_empty = true;
    bit_count = 0U;
  }
  if (b_q_in < 15) {
    code_val = static_cast<uint16_T>(
        (1U << static_cast<uint32_T>(b_k_in) | r_in) & 4095U);
    b0 = static_cast<uint8_T>((static_cast<uint32_T>(b_q_in) + b_k_in) + 1U);
  } else {
    code_val = static_cast<uint16_T>((b_u_in & 1023U) | 2048U);
    b0 = 27U;
  }
  bit_count = static_cast<uint8_T>(bit_count + b0);
  tdata_out_out = 0U;
  tvalid_out_out = false;
  tlast_out_out = false;
  if (bit_count < 32) {
    int32_T kin;
    if (32U - bit_count >= 12U) {
      kin = 0;
    } else {
      kin = static_cast<uint16_T>(
          static_cast<uint16_T>(code_val
                                << static_cast<int32_T>(32U - bit_count)) &
          4095);
    }
    buf_hi |= static_cast<uint16_T>(kin);
    if (tlast_in) {
      tdata_out_out = buf_hi;
      tvalid_out_out = true;
      tlast_out_out = true;
      buf_hi = 0U;
      bit_count = 0U;
    }
  } else if (bit_count == 32) {
    tdata_out_out = buf_hi | code_val;
    tvalid_out_out = true;
    tlast_out_out = tlast_in;
    buf_hi = 0U;
    bit_count = 0U;
  } else {
    uint16_T b;
    bit_count = static_cast<uint8_T>((bit_count - 32U) & 15U);
    if (-bit_count == 0) {
      b = code_val;
    } else if (bit_count >= 12) {
      b = 0U;
    } else {
      b = static_cast<uint16_T>(code_val >> bit_count);
    }
    tdata_out_out = buf_hi | b;
    tvalid_out_out = true;
    if (tlast_in) {
      buf_hi = 0U;
      bit_count = 0U;
    } else {
      int32_T kin;
      kin = static_cast<int32_T>((32U - bit_count) & 31U);
      if (kin != 0) {
        if (kin >= 12) {
          code_val = 0U;
        } else {
          code_val = static_cast<uint16_T>(
              static_cast<uint16_T>(code_val << kin) & 4095);
        }
      }
      buf_hi = code_val;
    }
  }
  b_st.site = &b_emlrtRSI;
  coder::b_golomb_rice_encode_fixpt_logg(b_st, b_q_in, r_in, b_k_in, b_u_in,
                                         tlast_in, reset, tdata_out_out,
                                         tvalid_out_out, tlast_out_out);
  *tdata_out = tdata_out_out;
  *tvalid_out = tvalid_out_out;
  *tlast_out = tlast_out_out;
}
