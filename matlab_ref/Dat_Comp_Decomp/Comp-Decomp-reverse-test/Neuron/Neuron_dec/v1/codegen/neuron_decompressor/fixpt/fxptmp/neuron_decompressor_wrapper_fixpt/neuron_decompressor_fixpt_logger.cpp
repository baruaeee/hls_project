#include "neuron_decompressor_fixpt_logger.h"
#include "neuron_decompressor_wrapper_fixpt_hdl_mex_data.h"
#include "neuron_decompressor_wrapper_fixpt_hdl_mex_types.h"
#include "nullAssignment.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cstring>
#include <emmintrin.h>

static real_T iterCount;

static boolean_T iterCount_not_empty;

static coder::array<int16_T, 2U> p;

static boolean_T p_not_empty;

static coder::array<int16_T, 2U> b_p;

static boolean_T b_p_not_empty;

static coder::array<boolean_T, 2U> c_p;

static boolean_T c_p_not_empty;

static coder::array<int16_T, 2U> d_p;

static boolean_T d_p_not_empty;

static coder::array<int16_T, 2U> e_p;

static boolean_T e_p_not_empty;

static emlrtRSInfo c_emlrtRSI{
    13, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo d_emlrtRSI{
    14, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo e_emlrtRSI{
    15, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo f_emlrtRSI{
    16, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo g_emlrtRSI{
    17, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo h_emlrtRSI{
    28, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo i_emlrtRSI{
    29, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo j_emlrtRSI{
    30, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo k_emlrtRSI{
    31, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo l_emlrtRSI{
    32, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo m_emlrtRSI{
    79, "residual_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo v_emlrtRSI{
    126, "predicted_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo w_emlrtRSI{
    173, "reset_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo x_emlrtRSI{
    220, "x_rec_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRSInfo y_emlrtRSI{
    267, "predicted_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtMCInfo b_emlrtMCI{
    21, 20, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtMCInfo c_emlrtMCI{
    21, 13, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo emlrtRTEI{
    27, 9, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo b_emlrtRTEI{
    74, 9, "residual_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo f_emlrtRTEI{
    121, 9, "predicted_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo g_emlrtRTEI{
    168, 9, "reset_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo h_emlrtRTEI{
    215, 9, "x_rec_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo i_emlrtRTEI{
    262, 9, "predicted_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static const int32_T iv[4]{0, 1, 2, 3};

static emlrtRSInfo ab_emlrtRSI{
    21, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo j_emlrtRTEI{
    36, 16, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo k_emlrtRTEI{
    83, 16, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo l_emlrtRTEI{
    130, 16, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo m_emlrtRTEI{
    177, 16, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static emlrtRTEInfo n_emlrtRTEI{
    224, 16, "neuron_decompressor_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/codegen/"
    "neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
    "r_fixpt_logger.m"};

static const mxArray *MException(const emlrtStack &sp, const mxArray *m,
                                 const mxArray *m1, emlrtMCInfo &location);

static void b_throw(const emlrtStack &sp, const mxArray *m,
                    emlrtMCInfo &location);

namespace coder {
static void b_reset_TB_logger(const emlrtStack &sp, array<boolean_T, 2U> &out);

static void predicted_TB_logger(const emlrtStack &sp, array<int16_T, 2U> &out);

static void predicted_TB_logger(const emlrtStack &sp, int16_T v);

static void predicted_in_TB_logger(const emlrtStack &sp,
                                   array<int16_T, 2U> &out);

static void predicted_in_TB_logger(const emlrtStack &sp, int16_T v);

static void reset_TB_logger(const emlrtStack &sp, boolean_T v);

static void residual_in_TB_logger(const emlrtStack &sp,
                                  array<int16_T, 2U> &out);

static void residual_in_TB_logger(const emlrtStack &sp, int16_T v);

static void x_rec_TB_logger(const emlrtStack &sp, array<int16_T, 2U> &out);

static void x_rec_TB_logger(const emlrtStack &sp, int16_T v);

} // namespace coder

static const mxArray *MException(const emlrtStack &sp, const mxArray *m,
                                 const mxArray *m1, emlrtMCInfo &location)
{
  const mxArray *pArrays[2];
  const mxArray *m2;
  pArrays[0] = m;
  pArrays[1] = m1;
  return emlrtCallMATLABR2012b((emlrtConstCTX)&sp, 1, &m2, 2, &pArrays[0],
                               "MException", true, &location);
}

static void b_throw(const emlrtStack &sp, const mxArray *m,
                    emlrtMCInfo &location)
{
  emlrtCallMATLABR2012b((emlrtConstCTX)&sp, 0, nullptr, 1, &m, "throw", true,
                        &location);
}

namespace coder {
static void b_reset_TB_logger(const emlrtStack &sp, array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> idx;
  array<boolean_T, 2U> b;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack e_st;
  emlrtStack st;
  int32_T k0;
  int32_T loop_ub;
  int32_T nxout;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  e_st.prev = &d_st;
  e_st.tls = d_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!c_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &g_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = c_p.size(1);
  out.set_size(&l_emlrtRTEI, &sp, 1, c_p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = c_p[k];
  }
  st.site = &w_emlrtRSI;
  idx.set_size(&l_emlrtRTEI, &st, c_p.size(1));
  nxout = (c_p.size(1) / 4) << 2;
  k0 = nxout - 4;
  for (int32_T k{0}; k <= k0; k += 4) {
    _mm_storeu_si128(
        (__m128i *)&idx[k],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(k),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T k{nxout}; k < loop_ub; k++) {
    idx[k] = k + 1;
  }
  b_st.site = &n_emlrtRSI;
  c_p_not_empty = true;
  nxout = 0;
  while (nxout <= c_p.size(1) - 1) {
    if (idx[nxout] > c_p.size(1)) {
      c_p_not_empty = false;
      break;
    } else {
      nxout++;
    }
  }
  if (!c_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&b_st, &c_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &o_emlrtRSI;
  c_st.site = &p_emlrtRSI;
  b.set_size(&l_emlrtRTEI, &c_st, 1, c_p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &s_emlrtRSI;
  if (c_p.size(1) > 2147483646) {
    e_st.site = &t_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &q_emlrtRSI;
  nxout = 0;
  d_st.site = &u_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &t_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = c_p.size(1) - nxout;
  k0 = -1;
  c_st.site = &r_emlrtRSI;
  if (c_p.size(1) > 2147483646) {
    d_st.site = &t_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      c_p[k0] = c_p[k];
    }
  }
  if (nxout > c_p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &d_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  c_p.set_size(&l_emlrtRTEI, &b_st, c_p.size(0), nxout);
  c_p_not_empty = (c_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void predicted_TB_logger(const emlrtStack &sp, int16_T v)
{
  if (!e_p_not_empty) {
    e_p.set_size(&n_emlrtRTEI, &sp, 1, 1);
    e_p[0] = v;
    e_p_not_empty = true;
  } else {
    int32_T i;
    i = e_p.size(1);
    e_p.set_size(&n_emlrtRTEI, &sp, e_p.size(0), e_p.size(1) + 1);
    e_p[i] = v;
  }
}

static void predicted_TB_logger(const emlrtStack &sp, array<int16_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!e_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &i_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = e_p.size(1);
  out.set_size(&n_emlrtRTEI, &sp, 1, e_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = e_p[i];
  }
  r.set_size(&n_emlrtRTEI, &sp, e_p.size(1));
  scalarLB = (e_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &y_emlrtRSI;
  internal::nullAssignment(st, e_p, r);
  e_p_not_empty = (e_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void predicted_in_TB_logger(const emlrtStack &sp,
                                   array<int16_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!b_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &f_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = b_p.size(1);
  out.set_size(&k_emlrtRTEI, &sp, 1, b_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = b_p[i];
  }
  r.set_size(&k_emlrtRTEI, &sp, b_p.size(1));
  scalarLB = (b_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &v_emlrtRSI;
  internal::nullAssignment(st, b_p, r);
  b_p_not_empty = (b_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void predicted_in_TB_logger(const emlrtStack &sp, int16_T v)
{
  if (!b_p_not_empty) {
    b_p.set_size(&k_emlrtRTEI, &sp, 1, 1);
    b_p[0] = v;
    b_p_not_empty = true;
  } else {
    int32_T i;
    i = b_p.size(1);
    b_p.set_size(&k_emlrtRTEI, &sp, b_p.size(0), b_p.size(1) + 1);
    b_p[i] = v;
  }
}

static void reset_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!c_p_not_empty) {
    c_p.set_size(&l_emlrtRTEI, &sp, 1, 1);
    c_p[0] = v;
    c_p_not_empty = true;
  } else {
    int32_T i;
    i = c_p.size(1);
    c_p.set_size(&l_emlrtRTEI, &sp, c_p.size(0), c_p.size(1) + 1);
    c_p[i] = v;
  }
}

static void residual_in_TB_logger(const emlrtStack &sp, array<int16_T, 2U> &out)
{
  array<int32_T, 1U> idx;
  array<boolean_T, 2U> b;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack e_st;
  emlrtStack st;
  int32_T k0;
  int32_T loop_ub;
  int32_T nxout;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  e_st.prev = &d_st;
  e_st.tls = d_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &b_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = p.size(1);
  out.set_size(&j_emlrtRTEI, &sp, 1, p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = p[k];
  }
  st.site = &m_emlrtRSI;
  idx.set_size(&j_emlrtRTEI, &st, p.size(1));
  nxout = (p.size(1) / 4) << 2;
  k0 = nxout - 4;
  for (int32_T k{0}; k <= k0; k += 4) {
    _mm_storeu_si128(
        (__m128i *)&idx[k],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(k),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T k{nxout}; k < loop_ub; k++) {
    idx[k] = k + 1;
  }
  b_st.site = &n_emlrtRSI;
  p_not_empty = true;
  nxout = 0;
  while (nxout <= p.size(1) - 1) {
    if (idx[nxout] > p.size(1)) {
      p_not_empty = false;
      break;
    } else {
      nxout++;
    }
  }
  if (!p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&b_st, &c_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &o_emlrtRSI;
  c_st.site = &p_emlrtRSI;
  b.set_size(&j_emlrtRTEI, &c_st, 1, p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &s_emlrtRSI;
  if (p.size(1) > 2147483646) {
    e_st.site = &t_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &q_emlrtRSI;
  nxout = 0;
  d_st.site = &u_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &t_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = p.size(1) - nxout;
  k0 = -1;
  c_st.site = &r_emlrtRSI;
  if (p.size(1) > 2147483646) {
    d_st.site = &t_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      p[k0] = p[k];
    }
  }
  if (nxout > p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &d_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  p.set_size(&j_emlrtRTEI, &b_st, p.size(0), nxout);
  p_not_empty = (p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void residual_in_TB_logger(const emlrtStack &sp, int16_T v)
{
  if (!p_not_empty) {
    p.set_size(&j_emlrtRTEI, &sp, 1, 1);
    p[0] = v;
    p_not_empty = true;
  } else {
    int32_T i;
    i = p.size(1);
    p.set_size(&j_emlrtRTEI, &sp, p.size(0), p.size(1) + 1);
    p[i] = v;
  }
}

static void x_rec_TB_logger(const emlrtStack &sp, array<int16_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!d_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &h_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = d_p.size(1);
  out.set_size(&m_emlrtRTEI, &sp, 1, d_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = d_p[i];
  }
  r.set_size(&m_emlrtRTEI, &sp, d_p.size(1));
  scalarLB = (d_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &x_emlrtRSI;
  internal::nullAssignment(st, d_p, r);
  d_p_not_empty = (d_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void x_rec_TB_logger(const emlrtStack &sp, int16_T v)
{
  if (!d_p_not_empty) {
    d_p.set_size(&m_emlrtRTEI, &sp, 1, 1);
    d_p[0] = v;
    d_p_not_empty = true;
  } else {
    int32_T i;
    i = d_p.size(1);
    d_p.set_size(&m_emlrtRTEI, &sp, d_p.size(0), d_p.size(1) + 1);
    d_p[i] = v;
  }
}

} // namespace coder
void c_neuron_decompressor_fixpt_log()
{
  iterCount = 0.0;
  iterCount_not_empty = true;
}

namespace coder {
void e_neuron_decompressor_fixpt_log(const emlrtStack &sp, int16_T varargin_1,
                                     int16_T varargin_2, boolean_T varargin_3,
                                     int16_T varargin_4, int16_T varargin_5)
{
  static const int32_T b_iv[2]{1, 30};
  static const int32_T iv1[2]{1, 34};
  static const char_T b_u[34]{'R', 'e', 't', 'u', 'r', 'n', ' ', 'e', 'a',
                              'r', 'l', 'y', ' ', 'f', 'o', 'r', ' ', 'i',
                              'n', 'p', 'u', 't', ' ', 'c', 'o', 'm', 'p',
                              'u', 't', 'a', 't', 'i', 'o', 'n'};
  static const char_T u[30]{'C', 'o', 'd', 'e', 'r', ':', 'F', 'X', 'P', 'C',
                            'O', 'N', 'V', ':', 'M', 'A', 'T', 'L', 'A', 'B',
                            'S', 'i', 'm', 'B', 'a', 'i', 'l', 'O', 'u', 't'};
  emlrtStack st;
  const mxArray *b_y;
  const mxArray *m;
  const mxArray *y;
  st.prev = &sp;
  st.tls = sp.tls;
  st.site = &c_emlrtRSI;
  residual_in_TB_logger(st, varargin_1);
  st.site = &d_emlrtRSI;
  predicted_in_TB_logger(st, varargin_2);
  st.site = &e_emlrtRSI;
  reset_TB_logger(st, varargin_3);
  st.site = &f_emlrtRSI;
  x_rec_TB_logger(st, varargin_4);
  st.site = &g_emlrtRSI;
  predicted_TB_logger(st, varargin_5);
  iterCount++;
  if (iterCount >= rtInf) {
    y = nullptr;
    m = emlrtCreateCharArray(2, &b_iv[0]);
    emlrtInitCharArrayR2013a((emlrtConstCTX)&sp, 30, m, &u[0]);
    emlrtAssign(&y, m);
    b_y = nullptr;
    m = emlrtCreateCharArray(2, &iv1[0]);
    emlrtInitCharArrayR2013a((emlrtConstCTX)&sp, 34, m, &b_u[0]);
    emlrtAssign(&b_y, m);
    st.site = &ab_emlrtRSI;
    b_throw(st, MException(st, y, b_y, b_emlrtMCI), c_emlrtMCI);
  }
}

void neuron_decompressor_fixpt_logger(const emlrtStack *sp,
                                      struct0_T *loggedData)
{
  emlrtStack st;
  st.prev = sp;
  st.tls = sp->tls;
  if (!iterCount_not_empty) {
    emlrtErrorWithMessageIdR2018a(sp, &emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  st.site = &h_emlrtRSI;
  residual_in_TB_logger(st, loggedData->inputs.residual_in);
  st.site = &i_emlrtRSI;
  predicted_in_TB_logger(st, loggedData->inputs.predicted_in);
  st.site = &j_emlrtRSI;
  b_reset_TB_logger(st, loggedData->inputs.reset);
  st.site = &k_emlrtRSI;
  x_rec_TB_logger(st, loggedData->outputs.x_rec);
  st.site = &l_emlrtRSI;
  predicted_TB_logger(st, loggedData->outputs.predicted);
  loggedData->iterCount = iterCount;
}

} // namespace coder
void predicted_TB_logger_emx_free()
{
}

void predicted_TB_logger_emx_init()
{
}

void predicted_TB_logger_init()
{
  e_p_not_empty = false;
}

void predicted_in_TB_logger_emx_free()
{
}

void predicted_in_TB_logger_emx_init()
{
}

void predicted_in_TB_logger_init()
{
  b_p_not_empty = false;
}

void reset_TB_logger_emx_free()
{
}

void reset_TB_logger_emx_init()
{
}

void reset_TB_logger_init()
{
  c_p_not_empty = false;
}

void residual_in_TB_logger_emx_free()
{
}

void residual_in_TB_logger_emx_init()
{
}

void residual_in_TB_logger_init()
{
  p_not_empty = false;
}

void x_rec_TB_logger_emx_free()
{
}

void x_rec_TB_logger_emx_init()
{
}

void x_rec_TB_logger_init()
{
  d_p_not_empty = false;
}
