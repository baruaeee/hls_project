#include "_coder_stage_b_predictor_qr_wrapper_fixpt_hdl_mex_api.h"
#include "rt_nonfinite.h"
#include "stage_b_predictor_qr_fixpt_logger.h"
#include "stage_b_predictor_qr_wrapper_fixpt.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_data.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_types.h"
#include "coder_array.h"

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier);

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId);

static const mxArray *b_emlrt_marshallOut(const boolean_T u);

static real_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                 const emlrtMsgIdentifier *msgId);

static boolean_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                    const emlrtMsgIdentifier *msgId);

static real_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                               const char_T *identifier);

static real_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                               const emlrtMsgIdentifier *parentId);

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u);

static const mxArray *emlrt_marshallOut(const coder::array<uint8_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const coder::array<uint16_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const coder::array<int16_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const uint8_T u);

static const mxArray *emlrt_marshallOut(const uint16_T u);

static const mxArray *emlrt_marshallOut(const real_T u);

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  boolean_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = b_emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId)
{
  boolean_T y;
  y = d_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static const mxArray *b_emlrt_marshallOut(const boolean_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateLogicalScalar(u);
  emlrtAssign(&y, m);
  return y;
}

static real_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                 const emlrtMsgIdentifier *msgId)
{
  static const int32_T dims{0};
  real_T ret;
  emlrtCheckBuiltInR2012b((emlrtConstCTX)&sp, msgId, src, "double", false, 0U,
                          (const void *)&dims);
  ret = *static_cast<real_T *>(emlrtMxGetData(src));
  emlrtDestroyArray(&src);
  return ret;
}

static boolean_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                    const emlrtMsgIdentifier *msgId)
{
  static const int32_T dims{0};
  boolean_T ret;
  emlrtCheckBuiltInR2012b((emlrtConstCTX)&sp, msgId, src, "logical", false, 0U,
                          (const void *)&dims);
  ret = *emlrtMxGetLogicals(src);
  emlrtDestroyArray(&src);
  return ret;
}

static real_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                               const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  real_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static real_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                               const emlrtMsgIdentifier *parentId)
{
  real_T y;
  y = c_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u)
{
  static const char_T *sv2[7]{"residual", "u_out",      "k_out",    "q_out",
                              "r_out",    "escape_out", "predicted"};
  static const char_T *sv[3]{"inputs", "outputs", "iterCount"};
  static const char_T *sv1[2]{"x_in", "reset"};
  const mxArray *b_y;
  const mxArray *c_y;
  const mxArray *d_y;
  const mxArray *e_y;
  const mxArray *f_y;
  const mxArray *g_y;
  const mxArray *m;
  const mxArray *y;
  int32_T b_iv[2];
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv[0]));
  b_y = nullptr;
  emlrtAssign(&b_y, emlrtCreateStructMatrix(1, 1, 2, (const char_T **)&sv1[0]));
  emlrtSetFieldR2017b(b_y, 0, "x_in", emlrt_marshallOut(sp, u.inputs.x_in), 0);
  c_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&c_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", c_y, 1);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  d_y = nullptr;
  emlrtAssign(&d_y, emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&sv2[0]));
  emlrtSetFieldR2017b(d_y, 0, "residual",
                      emlrt_marshallOut(sp, u.outputs.residual), 0);
  emlrtSetFieldR2017b(d_y, 0, "u_out", emlrt_marshallOut(sp, u.outputs.u_out),
                      1);
  e_y = nullptr;
  emlrtAssign(&e_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, d_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.k_out), true, false));
  emlrtSetFieldR2017b(d_y, 0, "k_out", e_y, 2);
  f_y = nullptr;
  emlrtAssign(&f_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, e_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.q_out), true, false));
  emlrtSetFieldR2017b(d_y, 0, "q_out", f_y, 3);
  emlrtSetFieldR2017b(d_y, 0, "r_out", emlrt_marshallOut(sp, u.outputs.r_out),
                      4);
  g_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.escape_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.escape_out.size(1), m,
                        &u.outputs.escape_out[0]);
  emlrtAssign(&g_y, m);
  emlrtSetFieldR2017b(d_y, 0, "escape_out", g_y, 5);
  emlrtSetFieldR2017b(d_y, 0, "predicted",
                      emlrt_marshallOut(sp, u.outputs.predicted), 6);
  emlrtSetFieldR2017b(y, 0, "outputs", d_y, 1);
  emlrtSetFieldR2017b(y, 0, "iterCount", emlrt_marshallOut(u.iterCount), 2);
  return y;
}

static const mxArray *emlrt_marshallOut(const coder::array<uint8_T, 2U> &u)
{
  const mxArray *m;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint8_T *pData;
  y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT8_CLASS, mxREAL);
  pData = static_cast<uint8_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.size(1); b_i++) {
    pData[i] = u[b_i];
    i++;
  }
  emlrtAssign(&y, m);
  return y;
}

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const coder::array<uint16_T, 2U> &u)
{
  const mxArray *b_y;
  const mxArray *m;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint16_T *pData;
  y = nullptr;
  b_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT16_CLASS, mxREAL);
  pData = static_cast<uint16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.size(1); b_i++) {
    pData[i] = u[b_i];
    i++;
  }
  emlrtAssign(&b_y, m);
  emlrtAssign(&y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, c_eml_mx,
                                      "simulinkarray", b_y, true, false));
  return y;
}

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const coder::array<int16_T, 2U> &u)
{
  const mxArray *b_y;
  const mxArray *m;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  int16_T *pData;
  y = nullptr;
  b_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxINT16_CLASS, mxREAL);
  pData = static_cast<int16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.size(1); b_i++) {
    pData[i] = u[b_i];
    i++;
  }
  emlrtAssign(&b_y, m);
  emlrtAssign(&y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, b_eml_mx,
                                      "simulinkarray", b_y, true, false));
  return y;
}

static const mxArray *emlrt_marshallOut(const uint8_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateNumericMatrix(1, 1, mxUINT8_CLASS, mxREAL);
  *static_cast<uint8_T *>(emlrtMxGetData(m)) = u;
  emlrtAssign(&y, m);
  return y;
}

static const mxArray *emlrt_marshallOut(const uint16_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateNumericMatrix(1, 1, mxUINT16_CLASS, mxREAL);
  *static_cast<uint16_T *>(emlrtMxGetData(m)) = u;
  emlrtAssign(&y, m);
  return y;
}

static const mxArray *emlrt_marshallOut(const real_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateDoubleScalar(u);
  emlrtAssign(&y, m);
  return y;
}

void d_stage_b_predictor_qr_fixpt_lo(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::stage_b_predictor_qr_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

void d_stage_b_predictor_qr_wrapper_(const mxArray *const prhs[2], int32_T nlhs,
                                     const mxArray *plhs[7])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  real_T predicted;
  real_T residual;
  real_T x_in;
  uint16_T r_out;
  uint16_T u_out;
  uint8_T k_out;
  uint8_T q_out;
  boolean_T escape_out;
  boolean_T reset;
  st.tls = emlrtRootTLSGlobal;

  x_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "x_in");
  reset = b_emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "reset");

  stage_b_predictor_qr_wrapper_fixpt(&st, x_in, reset, &residual, &u_out,
                                     &k_out, &q_out, &r_out, &escape_out,
                                     &predicted);

  plhs[0] = emlrt_marshallOut(residual);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(u_out);
  }
  if (nlhs > 2) {
    plhs[2] = emlrt_marshallOut(k_out);
  }
  if (nlhs > 3) {
    plhs[3] = emlrt_marshallOut(q_out);
  }
  if (nlhs > 4) {
    plhs[4] = emlrt_marshallOut(r_out);
  }
  if (nlhs > 5) {
    plhs[5] = b_emlrt_marshallOut(escape_out);
  }
  if (nlhs > 6) {
    plhs[6] = emlrt_marshallOut(predicted);
  }
}
