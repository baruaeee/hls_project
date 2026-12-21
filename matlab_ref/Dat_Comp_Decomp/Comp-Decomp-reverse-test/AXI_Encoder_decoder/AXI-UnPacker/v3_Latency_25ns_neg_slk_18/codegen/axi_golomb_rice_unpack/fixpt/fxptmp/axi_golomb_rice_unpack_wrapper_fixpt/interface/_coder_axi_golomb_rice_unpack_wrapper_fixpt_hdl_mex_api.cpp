#include "_coder_axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_api.h"
#include "axi_golomb_rice_unpack_fixpt_logger.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_data.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_types.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier);

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId);

static const mxArray *b_emlrt_marshallOut(const boolean_T u);

static uint8_T c_emlrt_marshallIn(const emlrtStack &sp,
                                  const mxArray *b_nullptr,
                                  const char_T *identifier);

static uint8_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                  const emlrtMsgIdentifier *parentId);

static uint32_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                   const emlrtMsgIdentifier *msgId);

static boolean_T e_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                    const emlrtMsgIdentifier *msgId);

static uint32_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                 const char_T *identifier);

static uint32_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                 const emlrtMsgIdentifier *parentId);

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u);

static const mxArray *emlrt_marshallOut(const coder::array<uint8_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const uint8_T u);

static const mxArray *emlrt_marshallOut(const uint16_T u);

static uint8_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                  const emlrtMsgIdentifier *msgId);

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

static uint8_T c_emlrt_marshallIn(const emlrtStack &sp,
                                  const mxArray *b_nullptr,
                                  const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  uint8_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = c_emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static uint8_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                  const emlrtMsgIdentifier *parentId)
{
  uint8_T y;
  y = f_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static uint32_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                   const emlrtMsgIdentifier *msgId)
{
  static const int32_T dims{0};
  uint32_T ret;
  emlrtCheckBuiltInR2012b((emlrtConstCTX)&sp, msgId, src, "uint32", false, 0U,
                          (const void *)&dims);
  ret = *static_cast<uint32_T *>(emlrtMxGetData(src));
  emlrtDestroyArray(&src);
  return ret;
}

static boolean_T e_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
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

static uint32_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                 const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  uint32_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static uint32_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                 const emlrtMsgIdentifier *parentId)
{
  uint32_T y;
  y = d_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u)
{
  static const char_T *sv2[7]{"q_out",         "r_out",     "u_esc_out",
                              "is_escape_out", "valid_out", "last_out",
                              "tready_out"};
  static const char_T *sv1[5]{"tdata_in", "tvalid_in", "tlast_in", "k_in",
                              "reset_rsvd"};
  static const char_T *sv[3]{"inputs", "outputs", "iterCount"};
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
  const mxArray *p_y;
  const mxArray *q_y;
  const mxArray *r_y;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint32_T *pData;
  uint16_T *b_pData;
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv[0]));
  b_y = nullptr;
  emlrtAssign(&b_y, emlrtCreateStructMatrix(1, 1, 5, (const char_T **)&sv1[0]));
  c_y = nullptr;
  d_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tdata_in.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT32_CLASS, mxREAL);
  pData = static_cast<uint32_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.inputs.tdata_in.size(1); b_i++) {
    pData[i] = u.inputs.tdata_in[b_i];
    i++;
  }
  emlrtAssign(&d_y, m);
  emlrtAssign(&c_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, b_eml_mx,
                                        "simulinkarray", d_y, true, false));
  emlrtSetFieldR2017b(b_y, 0, "tdata_in", c_y, 0);
  e_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tvalid_in.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.tvalid_in.size(1), m, &u.inputs.tvalid_in[0]);
  emlrtAssign(&e_y, m);
  emlrtSetFieldR2017b(b_y, 0, "tvalid_in", e_y, 1);
  f_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tlast_in.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.tlast_in.size(1), m, &u.inputs.tlast_in[0]);
  emlrtAssign(&f_y, m);
  emlrtSetFieldR2017b(b_y, 0, "tlast_in", f_y, 2);
  g_y = nullptr;
  emlrtAssign(&g_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, c_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.inputs.k_in), true, false));
  emlrtSetFieldR2017b(b_y, 0, "k_in", g_y, 3);
  h_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset_rsvd.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset_rsvd.size(1), m,
                        &u.inputs.reset_rsvd[0]);
  emlrtAssign(&h_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset_rsvd", h_y, 4);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  i_y = nullptr;
  emlrtAssign(&i_y, emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&sv2[0]));
  j_y = nullptr;
  emlrtAssign(&j_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, c_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.q_out), true, false));
  emlrtSetFieldR2017b(i_y, 0, "q_out", j_y, 0);
  k_y = nullptr;
  emlrtAssign(&k_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, d_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.r_out), true, false));
  emlrtSetFieldR2017b(i_y, 0, "r_out", k_y, 1);
  l_y = nullptr;
  m_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.u_esc_out.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT16_CLASS, mxREAL);
  b_pData = static_cast<uint16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.u_esc_out.size(1); b_i++) {
    b_pData[i] = u.outputs.u_esc_out[b_i];
    i++;
  }
  emlrtAssign(&m_y, m);
  emlrtAssign(&l_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, e_eml_mx,
                                        "simulinkarray", m_y, true, false));
  emlrtSetFieldR2017b(i_y, 0, "u_esc_out", l_y, 2);
  n_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.is_escape_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.is_escape_out.size(1), m,
                        &u.outputs.is_escape_out[0]);
  emlrtAssign(&n_y, m);
  emlrtSetFieldR2017b(i_y, 0, "is_escape_out", n_y, 3);
  o_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.valid_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.valid_out.size(1), m,
                        &u.outputs.valid_out[0]);
  emlrtAssign(&o_y, m);
  emlrtSetFieldR2017b(i_y, 0, "valid_out", o_y, 4);
  p_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.last_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.last_out.size(1), m, &u.outputs.last_out[0]);
  emlrtAssign(&p_y, m);
  emlrtSetFieldR2017b(i_y, 0, "last_out", p_y, 5);
  q_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tready_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tready_out.size(1), m,
                        &u.outputs.tready_out[0]);
  emlrtAssign(&q_y, m);
  emlrtSetFieldR2017b(i_y, 0, "tready_out", q_y, 6);
  emlrtSetFieldR2017b(y, 0, "outputs", i_y, 1);
  r_y = nullptr;
  m = emlrtCreateDoubleScalar(u.iterCount);
  emlrtAssign(&r_y, m);
  emlrtSetFieldR2017b(y, 0, "iterCount", r_y, 2);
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

static uint8_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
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

void d_axi_golomb_rice_unpack_wrappe(const mxArray *const prhs[5], int32_T nlhs,
                                     const mxArray *plhs[7])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  uint32_T tdata_in;
  uint16_T u_esc_out;
  uint8_T k_in;
  uint8_T q_out;
  uint8_T r_out;
  boolean_T is_escape_out;
  boolean_T last_out;
  boolean_T reset_rsvd;
  boolean_T tlast_in;
  boolean_T tready_out;
  boolean_T tvalid_in;
  boolean_T valid_out;
  st.tls = emlrtRootTLSGlobal;

  tdata_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "tdata_in");
  tvalid_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "tvalid_in");
  tlast_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[2]), "tlast_in");
  k_in = c_emlrt_marshallIn(st, emlrtAliasP(prhs[3]), "k_in");
  reset_rsvd = b_emlrt_marshallIn(st, emlrtAliasP(prhs[4]), "reset_rsvd");

  axi_golomb_rice_unpack_wrapper_fixpt(
      &st, tdata_in, tvalid_in, tlast_in, k_in, reset_rsvd, &q_out, &r_out,
      &u_esc_out, &is_escape_out, &valid_out, &last_out, &tready_out);

  plhs[0] = emlrt_marshallOut(q_out);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(r_out);
  }
  if (nlhs > 2) {
    plhs[2] = emlrt_marshallOut(u_esc_out);
  }
  if (nlhs > 3) {
    plhs[3] = b_emlrt_marshallOut(is_escape_out);
  }
  if (nlhs > 4) {
    plhs[4] = b_emlrt_marshallOut(valid_out);
  }
  if (nlhs > 5) {
    plhs[5] = b_emlrt_marshallOut(last_out);
  }
  if (nlhs > 6) {
    plhs[6] = b_emlrt_marshallOut(tready_out);
  }
}

void e_axi_golomb_rice_unpack_fixpt_(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::axi_golomb_rice_unpack_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}
