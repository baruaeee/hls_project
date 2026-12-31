#include "_coder_golomb_rice_encoder_wrapper_fixpt_hdl_mex_api.h"
#include "golomb_rice_encoder_fixpt_logger.h"
#include "golomb_rice_encoder_wrapper_fixpt.h"
#include "golomb_rice_encoder_wrapper_fixpt_hdl_mex_data.h"
#include "golomb_rice_encoder_wrapper_fixpt_hdl_mex_types.h"
#include "rt_nonfinite.h"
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
                                        const coder::array<int16_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const uint32_T u);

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
  static const char_T *sv2[10]{
      "tdata_out", "tvalid_out", "tlast_out", "residual",  "u_out",
      "k_out",     "q_out",      "r_out",     "predicted", "esc_out"};
  static const char_T *sv[3]{"inputs", "outputs", "iterCount"};
  static const char_T *sv1[3]{"x_in", "tlast_in", "reset"};
  const mxArray *b_y;
  const mxArray *c_y;
  const mxArray *d_y;
  const mxArray *e_y;
  const mxArray *f_y;
  const mxArray *g_y;
  const mxArray *h_y;
  const mxArray *i_y;
  const mxArray *j_y;
  const mxArray *k_y;
  const mxArray *l_y;
  const mxArray *m;
  const mxArray *m_y;
  const mxArray *n_y;
  const mxArray *o_y;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint32_T *pData;
  uint16_T *b_pData;
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv[0]));
  b_y = nullptr;
  emlrtAssign(&b_y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv1[0]));
  emlrtSetFieldR2017b(b_y, 0, "x_in", emlrt_marshallOut(sp, u.inputs.x_in), 0);
  c_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tlast_in.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.tlast_in.size(1), m, &u.inputs.tlast_in[0]);
  emlrtAssign(&c_y, m);
  emlrtSetFieldR2017b(b_y, 0, "tlast_in", c_y, 1);
  d_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&d_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", d_y, 2);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  e_y = nullptr;
  emlrtAssign(&e_y,
              emlrtCreateStructMatrix(1, 1, 10, (const char_T **)&sv2[0]));
  f_y = nullptr;
  g_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tdata_out.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT32_CLASS, mxREAL);
  pData = static_cast<uint32_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.tdata_out.size(1); b_i++) {
    pData[i] = u.outputs.tdata_out[b_i];
    i++;
  }
  emlrtAssign(&g_y, m);
  emlrtAssign(&f_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, c_eml_mx,
                                        "simulinkarray", g_y, true, false));
  emlrtSetFieldR2017b(e_y, 0, "tdata_out", f_y, 0);
  h_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tvalid_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tvalid_out.size(1), m,
                        &u.outputs.tvalid_out[0]);
  emlrtAssign(&h_y, m);
  emlrtSetFieldR2017b(e_y, 0, "tvalid_out", h_y, 1);
  i_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tlast_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tlast_out.size(1), m,
                        &u.outputs.tlast_out[0]);
  emlrtAssign(&i_y, m);
  emlrtSetFieldR2017b(e_y, 0, "tlast_out", i_y, 2);
  emlrtSetFieldR2017b(e_y, 0, "residual",
                      emlrt_marshallOut(sp, u.outputs.residual), 3);
  j_y = nullptr;
  k_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.u_out.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT16_CLASS, mxREAL);
  b_pData = static_cast<uint16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.u_out.size(1); b_i++) {
    b_pData[i] = u.outputs.u_out[b_i];
    i++;
  }
  emlrtAssign(&k_y, m);
  emlrtAssign(&j_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, d_eml_mx,
                                        "simulinkarray", k_y, true, false));
  emlrtSetFieldR2017b(e_y, 0, "u_out", j_y, 4);
  l_y = nullptr;
  emlrtAssign(&l_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, e_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.k_out), true, false));
  emlrtSetFieldR2017b(e_y, 0, "k_out", l_y, 5);
  m_y = nullptr;
  emlrtAssign(&m_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, f_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.q_out), true, false));
  emlrtSetFieldR2017b(e_y, 0, "q_out", m_y, 6);
  n_y = nullptr;
  emlrtAssign(&n_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, f_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.r_out), true, false));
  emlrtSetFieldR2017b(e_y, 0, "r_out", n_y, 7);
  emlrtSetFieldR2017b(e_y, 0, "predicted",
                      emlrt_marshallOut(sp, u.outputs.predicted), 8);
  o_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.esc_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.esc_out.size(1), m, &u.outputs.esc_out[0]);
  emlrtAssign(&o_y, m);
  emlrtSetFieldR2017b(e_y, 0, "esc_out", o_y, 9);
  emlrtSetFieldR2017b(y, 0, "outputs", e_y, 1);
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

static const mxArray *emlrt_marshallOut(const uint32_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateNumericMatrix(1, 1, mxUINT32_CLASS, mxREAL);
  *static_cast<uint32_T *>(emlrtMxGetData(m)) = u;
  emlrtAssign(&y, m);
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

void d_golomb_rice_encoder_fixpt_log(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::golomb_rice_encoder_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

void d_golomb_rice_encoder_wrapper_f(const mxArray *const prhs[3], int32_T nlhs,
                                     const mxArray *plhs[10])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  real_T predicted;
  real_T residual;
  real_T x_in;
  uint32_T tdata_out;
  uint16_T q_out;
  uint16_T r_out;
  uint16_T u_out;
  uint8_T k_out;
  boolean_T esc_out;
  boolean_T reset;
  boolean_T tlast_in;
  boolean_T tlast_out;
  boolean_T tvalid_out;
  st.tls = emlrtRootTLSGlobal;

  x_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "x_in");
  tlast_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "tlast_in");
  reset = b_emlrt_marshallIn(st, emlrtAliasP(prhs[2]), "reset");

  golomb_rice_encoder_wrapper_fixpt(
      &st, x_in, tlast_in, reset, &tdata_out, &tvalid_out, &tlast_out,
      &residual, &u_out, &k_out, &q_out, &r_out, &predicted, &esc_out);

  plhs[0] = emlrt_marshallOut(tdata_out);
  if (nlhs > 1) {
    plhs[1] = b_emlrt_marshallOut(tvalid_out);
  }
  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(tlast_out);
  }
  if (nlhs > 3) {
    plhs[3] = emlrt_marshallOut(residual);
  }
  if (nlhs > 4) {
    plhs[4] = emlrt_marshallOut(u_out);
  }
  if (nlhs > 5) {
    plhs[5] = emlrt_marshallOut(k_out);
  }
  if (nlhs > 6) {
    plhs[6] = emlrt_marshallOut(q_out);
  }
  if (nlhs > 7) {
    plhs[7] = emlrt_marshallOut(r_out);
  }
  if (nlhs > 8) {
    plhs[8] = emlrt_marshallOut(predicted);
  }
  if (nlhs > 9) {
    plhs[9] = b_emlrt_marshallOut(esc_out);
  }
}
