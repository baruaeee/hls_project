#include "unsigned_to_signed_wrapper_fixpt.h"
#include "rt_nonfinite.h"
#include "unsigned_to_signed_fixpt_logger.h"
#include "mwmathutil.h"

static emlrtRSInfo emlrtRSI{
    9, "unsigned_to_signed_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Map_signed_to_unsingned/"
    "Map-S-U-dec/codegen/unsigned_to_signed/fixpt/unsi"
    "gned_to_signed_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5, "unsigned_to_signed_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

real_T unsigned_to_signed_wrapper_fixpt(const emlrtStack *sp, real_T u_in)
{
  emlrtStack b_st;
  emlrtStack st;
  real_T e_out;
  int16_T e_out_out;
  uint16_T b_u_in;
  uint16_T u;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  e_out = muDoubleScalarFloor(u_in);
  if (muDoubleScalarIsNaN(e_out) || muDoubleScalarIsInf(e_out)) {
    e_out = 0.0;
  } else {
    e_out = muDoubleScalarRem(e_out, 1024.0);
  }
  b_u_in = static_cast<uint16_T>(
      static_cast<uint16_T>(static_cast<int16_T>(e_out)) & 1023);
  st.site = &emlrtRSI;
  u = static_cast<uint16_T>(b_u_in - static_cast<uint32_T>((b_u_in >> 1) << 1));
  if (u > 1023) {
    u = 1023U;
  }
  if (u == 0) {
    e_out_out = static_cast<int16_T>((b_u_in << 1) >> 2);
  } else {
    e_out_out =
        static_cast<int16_T>((-static_cast<int32_T>(b_u_in + 1U) << 1) >> 2);
  }
  b_st.site = &b_emlrtRSI;
  coder::b_unsigned_to_signed_fixpt_logg(b_st, b_u_in, e_out_out);
  return e_out_out;
}
