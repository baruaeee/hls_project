#include "signed_to_unsigned_wrapper_fixpt.h"
#include "rt_nonfinite.h"
#include "signed_to_unsigned_fixpt_logger.h"
#include "mwmathutil.h"

static emlrtRSInfo emlrtRSI{
    9, "signed_to_unsigned_wrapper_fixpt",
    "/MATLAB "
    "Drive/01_GR_Encoder/02_Map_signed_to_unsingned/codegen/signed_to_unsigned/"
    "fixpt/signed_to_unsigned_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5, "signed_to_unsigned_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

uint16_T signed_to_unsigned_wrapper_fixpt(const emlrtStack *sp, real_T e_in)
{
  emlrtStack b_st;
  emlrtStack st;
  real_T d;
  int16_T b_e_in;
  uint16_T u_out;
  boolean_T non_neg;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  d = muDoubleScalarFloor(e_in);
  if (muDoubleScalarIsNaN(d) || muDoubleScalarIsInf(d)) {
    d = 0.0;
  } else {
    d = muDoubleScalarRem(d, 2048.0);
  }
  if (static_cast<uint16_T>(static_cast<uint16_T>(static_cast<int16_T>(d)) &
                            1024) != 0) {
    b_e_in = static_cast<int16_T>(static_cast<int16_T>(d) | -1024);
  } else {
    b_e_in = static_cast<int16_T>(
        static_cast<uint16_T>(static_cast<int16_T>(d)) & 1023);
  }
  st.site = &emlrtRSI;
  non_neg = (b_e_in >= 0);
  if (non_neg) {
    int16_T i;
    i = b_e_in;
    if (b_e_in < 0) {
      i = 0;
    }
    u_out = static_cast<uint16_T>(static_cast<uint32_T>(i) << 1);
  } else {
    int16_T i;
    i = static_cast<int16_T>(static_cast<int16_T>(-2 * b_e_in) - 1);
    if (i < 0) {
      i = 0;
    }
    u_out = static_cast<uint16_T>(i);
  }
  b_st.site = &b_emlrtRSI;
  coder::b_signed_to_unsigned_fixpt_logg(b_st, b_e_in, u_out);
  return u_out;
}
