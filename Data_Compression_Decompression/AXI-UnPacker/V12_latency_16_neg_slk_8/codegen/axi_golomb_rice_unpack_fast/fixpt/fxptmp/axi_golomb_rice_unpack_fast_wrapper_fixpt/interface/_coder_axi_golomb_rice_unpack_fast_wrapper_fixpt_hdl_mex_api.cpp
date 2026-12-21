#include "_coder_axi_golomb_rice_unpack_fast_wrapper_fixpt_hdl_mex_api.h"
#include "axi_golomb_rice_unpack_fast_fixpt_logger.h"
#include "axi_golomb_rice_unpack_fast_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_fast_wrapper_fixpt_hdl_mex_data.h"
#include "axi_golomb_rice_unpack_fast_wrapper_fixpt_hdl_mex_types.h"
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

static const mxArray *emlrt_marshallOut(const uint32_T u);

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
  static const char_T *sv1[5]{"tdata_in", "tvalid_in", "tlast_in", "k_in",
                              "reset"};
  static const char_T *sv2[4]{"u_rec", "u_valid", "tready_out", "saw_tlast"};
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
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint32_T *pData;
  uint16_T *c_pData;
  uint8_T *b_pData;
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
  h_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.k_in.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT8_CLASS, mxREAL);
  b_pData = static_cast<uint8_T *>(emlrtMxGetData(m));
  i = 0;
  for (int32_T b_i{0}; b_i < u.inputs.k_in.size(1); b_i++) {
    b_pData[i] = u.inputs.k_in[b_i];
    i++;
  }
  emlrtAssign(&h_y, m);
  emlrtAssign(&g_y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, c_eml_mx,
                                        "simulinkarray", h_y, true, false));
  emlrtSetFieldR2017b(b_y, 0, "k_in", g_y, 3);
  i_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&i_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", i_y, 4);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  j_y = nullptr;
  emlrtAssign(&j_y, emlrtCreateStructMatrix(1, 1, 4, (const char_T **)&sv2[0]));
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
  emlrtSetFieldR2017b(j_y, 0, "u_rec", k_y, 0);
  m_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.u_valid.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.u_valid.size(1), m, &u.outputs.u_valid[0]);
  emlrtAssign(&m_y, m);
  emlrtSetFieldR2017b(j_y, 0, "u_valid", m_y, 1);
  n_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tready_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tready_out.size(1), m,
                        &u.outputs.tready_out[0]);
  emlrtAssign(&n_y, m);
  emlrtSetFieldR2017b(j_y, 0, "tready_out", n_y, 2);
  o_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.saw_tlast.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.saw_tlast.size(1), m,
                        &u.outputs.saw_tlast[0]);
  emlrtAssign(&o_y, m);
  emlrtSetFieldR2017b(j_y, 0, "saw_tlast", o_y, 3);
  emlrtSetFieldR2017b(y, 0, "outputs", j_y, 1);
  p_y = nullptr;
  m = emlrtCreateDoubleScalar(u.iterCount);
  emlrtAssign(&p_y, m);
  emlrtSetFieldR2017b(y, 0, "iterCount", p_y, 2);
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

void d_axi_golomb_rice_unpack_fast_w(const mxArray *const prhs[5], int32_T nlhs,
                                     const mxArray *plhs[4])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  uint32_T tdata_in;
  uint32_T u_rec;
  uint8_T k_in;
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
  k_in = c_emlrt_marshallIn(st, emlrtAliasP(prhs[3]), "k_in");
  reset = b_emlrt_marshallIn(st, emlrtAliasP(prhs[4]), "reset");

  axi_golomb_rice_unpack_fast_wrapper_fixpt(&st, tdata_in, tvalid_in, tlast_in,
                                            k_in, reset, &u_rec, &u_valid,
                                            &tready_out, &saw_tlast);

  plhs[0] = emlrt_marshallOut(u_rec);
  if (nlhs > 1) {
    plhs[1] = b_emlrt_marshallOut(u_valid);
  }
  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(tready_out);
  }
  if (nlhs > 3) {
    plhs[3] = b_emlrt_marshallOut(saw_tlast);
  }
}

void e_axi_golomb_rice_unpack_fast_f(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::axi_golomb_rice_unpack_fast_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}
