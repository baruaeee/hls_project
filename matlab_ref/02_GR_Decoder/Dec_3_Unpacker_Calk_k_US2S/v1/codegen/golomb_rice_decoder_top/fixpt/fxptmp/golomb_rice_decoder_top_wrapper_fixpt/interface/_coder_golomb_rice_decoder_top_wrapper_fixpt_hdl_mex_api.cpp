#include "_coder_golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_api.h"
#include "golomb_rice_decoder_top_fixpt_logger.h"
#include "golomb_rice_decoder_top_wrapper_fixpt.h"
#include "golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_data.h"
#include "golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_types.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier);

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId);

static const mxArray *b_emlrt_marshallOut(const boolean_T u);

static uint32_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                   const emlrtMsgIdentifier *msgId);

static boolean_T d_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                    const emlrtMsgIdentifier *msgId);

static uint32_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                 const char_T *identifier);

static uint32_T emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                 const emlrtMsgIdentifier *parentId);

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u);

static const mxArray *emlrt_marshallOut(const int16_T u);

static const mxArray *emlrt_marshallOut(const uint16_T u);

static const mxArray *emlrt_marshallOut(const uint8_T u);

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

static uint32_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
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
  y = c_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u)
{
  static const char_T *sv2[6]{"e_rec",      "u_rec",     "u_valid",
                              "tready_out", "saw_tlast", "k_used"};
  static const char_T *sv1[4]{"tdata_in", "tvalid_in", "tlast_in", "reset"};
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
  int16_T *b_pData;
  uint16_T *c_pData;
  uint8_T *d_pData;
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv[0]));
  b_y = nullptr;
  emlrtAssign(&b_y, emlrtCreateStructMatrix(1, 1, 4, (const char_T **)&sv1[0]));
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
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&g_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", g_y, 3);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  h_y = nullptr;
  emlrtAssign(&h_y, emlrtCreateStructMatrix(1, 1, 6, (const char_T **)&sv2[0]));
  i_y = nullptr;
  j_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.e_rec.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxINT16_CLASS, mxREAL);
  b_pData = static_cast<int16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.e_rec.size(1); b_i++) {
    b_pData[i] = u.outputs.e_rec[b_i];
    i++;
  }
  emlrtAssign(&j_y, m);
  emlrtAssign(&i_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, c_eml_mx,
                                        "simulinkarray", j_y, true, false));
  emlrtSetFieldR2017b(h_y, 0, "e_rec", i_y, 0);
  k_y = nullptr;
  l_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.u_rec.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT16_CLASS, mxREAL);
  c_pData = static_cast<uint16_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.u_rec.size(1); b_i++) {
    c_pData[i] = u.outputs.u_rec[b_i];
    i++;
  }
  emlrtAssign(&l_y, m);
  emlrtAssign(&k_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, d_eml_mx,
                                        "simulinkarray", l_y, true, false));
  emlrtSetFieldR2017b(h_y, 0, "u_rec", k_y, 1);
  m_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.u_valid.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.u_valid.size(1), m, &u.outputs.u_valid[0]);
  emlrtAssign(&m_y, m);
  emlrtSetFieldR2017b(h_y, 0, "u_valid", m_y, 2);
  n_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tready_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tready_out.size(1), m,
                        &u.outputs.tready_out[0]);
  emlrtAssign(&n_y, m);
  emlrtSetFieldR2017b(h_y, 0, "tready_out", n_y, 3);
  o_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.saw_tlast.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.saw_tlast.size(1), m,
                        &u.outputs.saw_tlast[0]);
  emlrtAssign(&o_y, m);
  emlrtSetFieldR2017b(h_y, 0, "saw_tlast", o_y, 4);
  p_y = nullptr;
  q_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.k_used.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT8_CLASS, mxREAL);
  d_pData = static_cast<uint8_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.outputs.k_used.size(1); b_i++) {
    d_pData[i] = u.outputs.k_used[b_i];
    i++;
  }
  emlrtAssign(&q_y, m);
  emlrtAssign(&p_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, e_eml_mx,
                                        "simulinkarray", q_y, true, false));
  emlrtSetFieldR2017b(h_y, 0, "k_used", p_y, 5);
  emlrtSetFieldR2017b(y, 0, "outputs", h_y, 1);
  r_y = nullptr;
  m = emlrtCreateDoubleScalar(u.iterCount);
  emlrtAssign(&r_y, m);
  emlrtSetFieldR2017b(y, 0, "iterCount", r_y, 2);
  return y;
}

static const mxArray *emlrt_marshallOut(const int16_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateNumericMatrix(1, 1, mxINT16_CLASS, mxREAL);
  *static_cast<int16_T *>(emlrtMxGetData(m)) = u;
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

void d_golomb_rice_decoder_top_wrapp(const mxArray *const prhs[4], int32_T nlhs,
                                     const mxArray *plhs[6])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  uint32_T tdata_in;
  int16_T e_rec;
  uint16_T u_rec;
  uint8_T k_used;
  boolean_T reset;
  boolean_T saw_tlast;
  boolean_T tlast_in;
  boolean_T tready_out;
  boolean_T tvalid_in;
  boolean_T u_valid;
  st.tls = emlrtRootTLSGlobal;

  tdata_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "tdata_in");
  tvalid_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "tvalid_in");
  tlast_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[2]), "tlast_in");
  reset = b_emlrt_marshallIn(st, emlrtAliasP(prhs[3]), "reset");

  golomb_rice_decoder_top_wrapper_fixpt(&st, tdata_in, tvalid_in, tlast_in,
                                        reset, &e_rec, &u_rec, &u_valid,
                                        &tready_out, &saw_tlast, &k_used);

  plhs[0] = emlrt_marshallOut(e_rec);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(u_rec);
  }
  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(u_valid);
  }
  if (nlhs > 3) {
    plhs[3] = b_emlrt_marshallOut(tready_out);
  }
  if (nlhs > 4) {
    plhs[4] = b_emlrt_marshallOut(saw_tlast);
  }
  if (nlhs > 5) {
    plhs[5] = emlrt_marshallOut(k_used);
  }
}

void e_golomb_rice_decoder_top_fixpt(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::golomb_rice_decoder_top_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}
