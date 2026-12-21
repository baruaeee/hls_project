#include "_coder_bit_feeder_stage1_wrapper_fixpt_hdl_mex_api.h"
#include "bit_feeder_stage1_fixpt_logger.h"
#include "bit_feeder_stage1_wrapper_fixpt.h"
#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_data.h"
#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_types.h"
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

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const coder::array<uint32_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const coder::array<uint8_T, 2U> &u);

static const mxArray *emlrt_marshallOut(const uint32_T u);

static const mxArray *emlrt_marshallOut(const uint8_T u);

static uint8_T f_emlrt_marshallIn(const emlrtStack &sp, const mxArray *src,
                                  const emlrtMsgIdentifier *msgId);

static boolean_T b_emlrt_marshallIn(const emlrtStack &sp, const mxArray *u,
                                    const emlrtMsgIdentifier *parentId)
{
  boolean_T y;
  y = e_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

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
                                        const coder::array<uint32_T, 2U> &u)
{
  const mxArray *b_y;
  const mxArray *m;
  const mxArray *y;
  int32_T b_iv[2];
  int32_T i;
  uint32_T *pData;
  y = nullptr;
  b_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.size(1);
  m = emlrtCreateNumericArray(2, &b_iv[0], mxUINT32_CLASS, mxREAL);
  pData = static_cast<uint32_T *>(emlrtMxGetData(m));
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

static const mxArray *emlrt_marshallOut(const emlrtStack &sp,
                                        const struct0_T &u)
{
  static const char_T *sv1[6]{"tdata_in",     "tvalid_in",     "tlast_in",
                              "consume_bits", "consume_valid", "reset"};
  static const char_T *sv2[4]{"msb_window_32", "avail_out", "tready_out",
                              "end_of_stream"};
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
  const mxArray *y;
  int32_T b_iv[2];
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 3, (const char_T **)&sv[0]));
  b_y = nullptr;
  emlrtAssign(&b_y, emlrtCreateStructMatrix(1, 1, 6, (const char_T **)&sv1[0]));
  emlrtSetFieldR2017b(b_y, 0, "tdata_in",
                      emlrt_marshallOut(sp, u.inputs.tdata_in), 0);
  c_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tvalid_in.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.tvalid_in.size(1), m, &u.inputs.tvalid_in[0]);
  emlrtAssign(&c_y, m);
  emlrtSetFieldR2017b(b_y, 0, "tvalid_in", c_y, 1);
  d_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.tlast_in.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.tlast_in.size(1), m, &u.inputs.tlast_in[0]);
  emlrtAssign(&d_y, m);
  emlrtSetFieldR2017b(b_y, 0, "tlast_in", d_y, 2);
  e_y = nullptr;
  emlrtAssign(&e_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, c_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.inputs.consume_bits), true, false));
  emlrtSetFieldR2017b(b_y, 0, "consume_bits", e_y, 3);
  f_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.consume_valid.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.consume_valid.size(1), m,
                        &u.inputs.consume_valid[0]);
  emlrtAssign(&f_y, m);
  emlrtSetFieldR2017b(b_y, 0, "consume_valid", f_y, 4);
  g_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.inputs.reset.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.inputs.reset.size(1), m, &u.inputs.reset[0]);
  emlrtAssign(&g_y, m);
  emlrtSetFieldR2017b(b_y, 0, "reset", g_y, 5);
  emlrtSetFieldR2017b(y, 0, "inputs", b_y, 0);
  h_y = nullptr;
  emlrtAssign(&h_y, emlrtCreateStructMatrix(1, 1, 4, (const char_T **)&sv2[0]));
  emlrtSetFieldR2017b(h_y, 0, "msb_window_32",
                      emlrt_marshallOut(sp, u.outputs.msb_window_32), 0);
  i_y = nullptr;
  emlrtAssign(&i_y, emlrtCreateFIR2013b(
                        (emlrtCTX)&sp, eml_mx, d_eml_mx, "simulinkarray",
                        emlrt_marshallOut(u.outputs.avail_out), true, false));
  emlrtSetFieldR2017b(h_y, 0, "avail_out", i_y, 1);
  j_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.tready_out.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.tready_out.size(1), m,
                        &u.outputs.tready_out[0]);
  emlrtAssign(&j_y, m);
  emlrtSetFieldR2017b(h_y, 0, "tready_out", j_y, 2);
  k_y = nullptr;
  b_iv[0] = 1;
  b_iv[1] = u.outputs.end_of_stream.size(1);
  m = emlrtCreateLogicalArray(2, &b_iv[0]);
  emlrtInitLogicalArray(u.outputs.end_of_stream.size(1), m,
                        &u.outputs.end_of_stream[0]);
  emlrtAssign(&k_y, m);
  emlrtSetFieldR2017b(h_y, 0, "end_of_stream", k_y, 3);
  emlrtSetFieldR2017b(y, 0, "outputs", h_y, 1);
  l_y = nullptr;
  m = emlrtCreateDoubleScalar(u.iterCount);
  emlrtAssign(&l_y, m);
  emlrtSetFieldR2017b(y, 0, "iterCount", l_y, 2);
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

void d_bit_feeder_stage1_fixpt_logge(const mxArray **plhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  struct0_T loggedData;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);

  coder::bit_feeder_stage1_fixpt_logger(&st, &loggedData);

  *plhs = emlrt_marshallOut(st, loggedData);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

void d_bit_feeder_stage1_wrapper_fix(const mxArray *const prhs[6], int32_T nlhs,
                                     const mxArray *plhs[4])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  uint32_T msb_window_32;
  uint32_T tdata_in;
  uint8_T avail_out;
  uint8_T consume_bits;
  boolean_T consume_valid;
  boolean_T end_of_stream;
  boolean_T reset;
  boolean_T tlast_in;
  boolean_T tready_out;
  boolean_T tvalid_in;
  st.tls = emlrtRootTLSGlobal;

  tdata_in = emlrt_marshallIn(st, emlrtAliasP(prhs[0]), "tdata_in");
  tvalid_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[1]), "tvalid_in");
  tlast_in = b_emlrt_marshallIn(st, emlrtAliasP(prhs[2]), "tlast_in");
  consume_bits = c_emlrt_marshallIn(st, emlrtAliasP(prhs[3]), "consume_bits");
  consume_valid = b_emlrt_marshallIn(st, emlrtAliasP(prhs[4]), "consume_valid");
  reset = b_emlrt_marshallIn(st, emlrtAliasP(prhs[5]), "reset");

  bit_feeder_stage1_wrapper_fixpt(
      &st, tdata_in, tvalid_in, tlast_in, consume_bits, consume_valid, reset,
      &msb_window_32, &avail_out, &tready_out, &end_of_stream);

  plhs[0] = emlrt_marshallOut(msb_window_32);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(avail_out);
  }
  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(tready_out);
  }
  if (nlhs > 3) {
    plhs[3] = b_emlrt_marshallOut(end_of_stream);
  }
}
