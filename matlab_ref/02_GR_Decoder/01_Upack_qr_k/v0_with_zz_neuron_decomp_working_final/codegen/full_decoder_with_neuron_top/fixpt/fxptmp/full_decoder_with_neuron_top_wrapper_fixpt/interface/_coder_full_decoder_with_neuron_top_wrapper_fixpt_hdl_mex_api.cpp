#include "_coder_full_decoder_with_neuron_top_wrapper_fixpt_hdl_mex_api.h"
#include "full_decoder_with_neuron_top_fixpt_logger.h"
#include "full_decoder_with_neuron_top_wrapper_fixpt.h"
#include "full_decoder_with_neuron_top_wrapper_fixpt_hdl_mex_data.h"
#include "full_decoder_with_neuron_top_wrapper_fixpt_hdl_mex_types.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp,
                                    const mxArray *b_nullptr,
                                    const char_T *identifier);

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId);

static const mxArray *b_emlrt_marshallOut(const boolean_T u);

static real_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                 const char_T *identifier);

static real_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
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

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const coder::array<int16_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const int16_T u);

static const mxArray *emlrt_marshallOut(const real_T u);

static real_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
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

static real_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *b_nullptr,
                                 const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  real_T y;
  thisId.fIdentifier = const_cast<const char_T *>(identifier);
  thisId.fParent = nullptr;
  thisId.bParentIsCell = false;
  y = c_emlrt_marshallIn(sp, emlrtAlias(b_nullptr), &thisId);
  emlrtDestroyArray(&b_nullptr);
  return y;
}

static real_T c_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                 const emlrtMsgIdentifier *parentId)
{
  real_T y;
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
  static const char_T *sv1[5]{"tdata_in", "tvalid_in", "tlast_in", "pred_in",
                              "reset"};
  static const char_T *sv2[5]{"x_rec_out", "pred_out", "x_valid", "tready_out",
                              "saw_tlast_out"};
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
  const mxArray *m;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint32_T *pData;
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
  emlrtSetFieldR2017b(b_y, 0, "pred_in",
                      emlrt_marshallOut(sp, u.inputs.pred_in), 3);
  g_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&g_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", g_y, 4);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  h_y = nullptr;
  emlrtAssign(&h_y, emlrtCreateStructMatrix(1, 1, 5, (const char_T **)&sv2[0]));
  emlrtSetFieldR2017b(h_y, 0, "x_rec_out",
                      emlrt_marshallOut(sp, u.outputs.x_rec_out), 0);
  emlrtSetFieldR2017b(h_y, 0, "pred_out",
                      emlrt_marshallOut(sp, u.outputs.pred_out), 1);
  i_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.x_valid.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.x_valid.size(1), m, &u.outputs.x_valid[0]);
  emlrtAssign(&i_y, m);
  emlrtSetFieldR2017b(h_y, 0, "x_valid", i_y, 2);
  j_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tready_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tready_out.size(1), m,
                        &u.outputs.tready_out[0]);
  emlrtAssign(&j_y, m);
  emlrtSetFieldR2017b(h_y, 0, "tready_out", j_y, 3);
  k_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.saw_tlast_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.saw_tlast_out.size(1), m,
                        &u.outputs.saw_tlast_out[0]);
  emlrtAssign(&k_y, m);
  emlrtSetFieldR2017b(h_y, 0, "saw_tlast_out", k_y, 4);
  emlrtSetFieldR2017b(y, 0, "outputs", h_y, 1);
  emlrtSetFieldR2017b(y, 0, "iterCount", emlrt_marshallOut(u.iterCount), 2);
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
  emlrtAssign(&y, emlrtCreateFIR2013b((emlrtCTX)&sp, eml_mx, c_eml_mx,
                                      "simulinkarray", b_y, true, false));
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

static const mxArray *emlrt_marshallOut(const real_T u)
{
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  m = emlrtCreateDoubleScalar(u);
  emlrtAssign(&y, m);
  return y;
}

static real_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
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

void f_full_decoder_with_neuron_top_(const mxArray *const prhs[5], int32_T nlhs,
                                     const mxArray *plhs[5])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  real_T pred_in;
  real_T pred_out;
  uint32_T tdata_in;
  int16_T x_rec_out;
  boolean_T reset;
  boolean_T saw_tlast_out;
  boolean_T tlast_in;
  boolean_T tready_out;
  boolean_T tvalid_in;
  boolean_T x_valid;
  st.tls = emlrtRootTLSGlobal;

  tdata_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "tdata_in");
  tvalid_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "tvalid_in");
  tlast_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[2]), "tlast_in");
  pred_in = c_emlrt_marshallIn(st, emlrtAliasP(prhs[3]), "pred_in");
  reset = b_emlrt_marshallIn(st, emlrtAliasP(prhs[4]), "reset");

  full_decoder_with_neuron_top_wrapper_fixpt(
      &st, tdata_in, tvalid_in, tlast_in, pred_in, reset, &x_rec_out, &pred_out,
      &x_valid, &tready_out, &saw_tlast_out);

  plhs[0] = emlrt_marshallOut(x_rec_out);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(pred_out);
  }
  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(x_valid);
  }
  if (nlhs > 3) {
    plhs[3] = b_emlrt_marshallOut(tready_out);
  }
  if (nlhs > 4) {
    plhs[4] = b_emlrt_marshallOut(saw_tlast_out);
  }
}

void g_full_decoder_with_neuron_top_(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::full_decoder_with_neuron_top_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}
