#include "_coder_golomb_rice_encode_wrapper_fixpt_hdl_mex_api.h"
#include "golomb_rice_encode_fixpt_logger.h"
#include "golomb_rice_encode_wrapper_fixpt.h"
#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_data.h"
#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_types.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

static uint16_T b_emlrt_marshallIn(const emlrtStack &sp,
                                   const mxArray *b_nullptr,
                                   const char_T *identifier);

static uint16_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                   const emlrtMsgIdentifier *parentId);

static const mxArray *b_emlrt_marshallOut(const boolean_T u);

static boolean_T c_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier);

static boolean_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId);

static uint8_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                  const emlrtMsgIdentifier *msgId);

static uint16_T e_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                   const emlrtMsgIdentifier *msgId);

static uint8_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                const char_T *identifier);

static uint8_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                const emlrtMsgIdentifier *parentId);

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u);

static const mxArray *emlrt_marshallOut(const coder::array<uint8_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const uint32_T u);

static boolean_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                    const emlrtMsgIdentifier *msgId);

static uint16_T b_emlrt_marshallIn(const emlrtStack &sp,
                                   const mxArray *b_nullptr,
                                   const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  uint16_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = b_emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static uint16_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                   const emlrtMsgIdentifier *parentId)
{
  uint16_T y;
  y = e_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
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

static boolean_T c_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  boolean_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = c_emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static boolean_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId)
{
  boolean_T y;
  y = f_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static uint8_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                  const emlrtMsgIdentifier *msgId)
{
  static const int32_T dims{0};
  uint8_T ret;
  emlrtCheckBuiltInR2012b((emlrtConstCTX)&sp, msgId, src, "uint8", false, 0U,
                          (const void *)&dims);
  ret = *static_cast<uint8_T *>(emlrtMxGetData(src));
  emlrtDestroyArray(&src);
  return ret;
}

static uint16_T e_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                   const emlrtMsgIdentifier *msgId)
{
  static const int32_T dims{0};
  uint16_T ret;
  emlrtCheckBuiltInR2012b((emlrtConstCTX)&sp, msgId, src, "uint16", false, 0U,
                          (const void *)&dims);
  ret = *static_cast<uint16_T *>(emlrtMxGetData(src));
  emlrtDestroyArray(&src);
  return ret;
}

static uint8_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  uint8_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static uint8_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                const emlrtMsgIdentifier *parentId)
{
  uint8_T y;
  y = d_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u)
{
  static const char_T *sv1[6]{"q_in", "r_in",     "k_in",
                              "u_in", "tlast_in", "reset"};
  static const char_T *sv[3]{"inputs", "outputs", "iterCount"};
  static const char_T *sv2[3]{"tdata_out", "tvalid_out", "tlast_out"};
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
  uint32_T *b_pData;
  uint16_T *pData;
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv[0]));
  b_y = nullptr;
  emlrtAssign(&b_y, emlrtCreateStructMatrix(1, 1, 6, (const char_T **)&sv1[0]));
  c_y = nullptr;
  emlrtAssign(&c_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, b_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.inputs.q_in), true, false));
  emlrtSetFieldR2017b(b_y, 0, "q_in", c_y, 0);
  d_y = nullptr;
  emlrtAssign(&d_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, c_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.inputs.r_in), true, false));
  emlrtSetFieldR2017b(b_y, 0, "r_in", d_y, 1);
  e_y = nullptr;
  emlrtAssign(&e_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, d_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.inputs.k_in), true, false));
  emlrtSetFieldR2017b(b_y, 0, "k_in", e_y, 2);
  f_y = nullptr;
  g_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.u_in.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT16_CLASS, mxREAL);
  pData = static_cast<uint16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.inputs.u_in.size(1); b_i++) {
    pData[i] = u.inputs.u_in[b_i];
    i++;
  }
  emlrtAssign(&g_y, m);
  emlrtAssign(&f_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, e_eml_mx,
                                        "simulinkarray", g_y, true, false));
  emlrtSetFieldR2017b(b_y, 0, "u_in", f_y, 3);
  h_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tlast_in.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.tlast_in.size(1), m, &u.inputs.tlast_in[0]);
  emlrtAssign(&h_y, m);
  emlrtSetFieldR2017b(b_y, 0, "tlast_in", h_y, 4);
  i_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&i_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", i_y, 5);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  j_y = nullptr;
  emlrtAssign(&j_y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv2[0]));
  k_y = nullptr;
  l_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tdata_out.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT32_CLASS, mxREAL);
  b_pData = static_cast<uint32_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.tdata_out.size(1); b_i++) {
    b_pData[i] = u.outputs.tdata_out[b_i];
    i++;
  }
  emlrtAssign(&l_y, m);
  emlrtAssign(&k_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, f_eml_mx,
                                        "simulinkarray", l_y, true, false));
  emlrtSetFieldR2017b(j_y, 0, "tdata_out", k_y, 0);
  m_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tvalid_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tvalid_out.size(1), m,
                        &u.outputs.tvalid_out[0]);
  emlrtAssign(&m_y, m);
  emlrtSetFieldR2017b(j_y, 0, "tvalid_out", m_y, 1);
  n_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tlast_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tlast_out.size(1), m,
                        &u.outputs.tlast_out[0]);
  emlrtAssign(&n_y, m);
  emlrtSetFieldR2017b(j_y, 0, "tlast_out", n_y, 2);
  emlrtSetFieldR2017b(y, 0, "outputs", j_y, 1);
  o_y = nullptr;
  m = emlrtCreateDoubleScalar(u.iterCount);
  emlrtAssign(&o_y, m);
  emlrtSetFieldR2017b(y, 0, "iterCount", o_y, 2);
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

static boolean_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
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

void d_golomb_rice_encode_fixpt_logg(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::golomb_rice_encode_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

void d_golomb_rice_encode_wrapper_fi(const mxArray *const prhs[6], int32_T nlhs,
                                     const mxArray *plhs[3])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  uint32_T tdata_out;
  uint16_T u_in;
  uint8_T k_in;
  uint8_T q_in;
  uint8_T r_in;
  boolean_T reset;
  boolean_T tlast_in;
  boolean_T tlast_out;
  boolean_T tvalid_out;
  st.tls = emlrtRootTLSGlobal;

  q_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "q_in");
  r_in = emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "r_in");
  k_in = emlrt_marshallIn(st, emlrtAliasP(prhs[2]), "k_in");
  u_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[3]), "u_in");
  tlast_in = c_emlrt_marshallIn(st, emlrtAliasP(prhs[4]), "tlast_in");
  reset = c_emlrt_marshallIn(st, emlrtAliasP(prhs[5]), "reset");

  golomb_rice_encode_wrapper_fixpt(&st, q_in, r_in, k_in, u_in, tlast_in, reset,
                                   &tdata_out, &tvalid_out, &tlast_out);

  plhs[0] = emlrt_marshallOut(tdata_out);
  if (nlhs > 1) {
    plhs[1] = b_emlrt_marshallOut(tvalid_out);
  }
  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(tlast_out);
  }
}
