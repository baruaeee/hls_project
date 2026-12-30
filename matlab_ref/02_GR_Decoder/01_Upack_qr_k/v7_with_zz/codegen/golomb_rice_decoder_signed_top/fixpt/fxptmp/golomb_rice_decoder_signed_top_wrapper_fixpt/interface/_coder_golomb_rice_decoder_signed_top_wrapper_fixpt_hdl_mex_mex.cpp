#include "_coder_golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_mex.h"
#include "_coder_golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_api.h"
#include "golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_data.h"
#include "golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_initialize.h"
#include "golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_terminate.h"
#include "rt_nonfinite.h"
#include <stdexcept>

void emlrtExceptionBridge();
void emlrtExceptionBridge()
{
  throw std::runtime_error("");
}
void golomb_rice_decoder_signed_top_fixpt_logger_mexFunction(int32_T nlhs,
                                                             mxArray *plhs[1],
                                                             int32_T nrhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  const mxArray *outputs;
  st.tls = emlrtRootTLSGlobal;

  if (nrhs != 0) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:WrongNumberOfInputs", 5, 12, 0, 4,
                        43, "golomb_rice_decoder_signed_top_fixpt_logger");
  }
  if (nlhs > 1) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:TooManyOutputArguments", 3, 4, 43,
                        "golomb_rice_decoder_signed_top_fixpt_logger");
  }

  g_golomb_rice_decoder_signed_to(&outputs);

  emlrtReturnArrays(1, &plhs[0], &outputs);
}

void golomb_rice_decoder_signed_top_wrapper_fixpt_mexFunction(
    int32_T nlhs, mxArray *plhs[4], int32_T nrhs, const mxArray *prhs[4])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  const mxArray *outputs[4];
  int32_T i;
  st.tls = emlrtRootTLSGlobal;

  if (nrhs != 4) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:WrongNumberOfInputs", 5, 12, 4, 4,
                        44, "golomb_rice_decoder_signed_top_wrapper_fixpt");
  }
  if (nlhs > 4) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:TooManyOutputArguments", 3, 4, 44,
                        "golomb_rice_decoder_signed_top_wrapper_fixpt");
  }

  f_golomb_rice_decoder_signed_to(prhs, nlhs, outputs);

  if (nlhs < 1) {
    i = 1;
  } else {
    i = nlhs;
  }
  emlrtReturnArrays(i, &plhs[0], &outputs[0]);
}

void mexFunction(int32_T nlhs, mxArray *plhs[], int32_T nrhs,
                 const mxArray *prhs[])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  const char_T *entryPointTemplateNames[2]{
      "golomb_rice_decoder_signed_top_wrapper_fixpt",
      "golomb_rice_decoder_signed_top_fixpt_logger"};
  mexAtExit(&golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_atexit);
  golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_initialize();
  st.tls = emlrtRootTLSGlobal;
  try {
    switch (emlrtGetEntryPointIndexR2016a(
        &st, nrhs, &prhs[0], (const char_T **)&entryPointTemplateNames[0], 2)) {
    case 0:
      golomb_rice_decoder_signed_top_wrapper_fixpt_mexFunction(
          nlhs, plhs, nrhs - 1, &prhs[1]);
      break;
    case 1:
      golomb_rice_decoder_signed_top_fixpt_logger_mexFunction(nlhs, plhs,
                                                              nrhs - 1);
      break;
    }
    golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_terminate();
  } catch (...) {
    emlrtCleanupOnException((emlrtCTX *)emlrtRootTLSGlobal);
    throw;
  }
}

emlrtCTX mexFunctionCreateRootTLS()
{
  emlrtCreateRootTLSR2022a(&emlrtRootTLSGlobal, &emlrtContextGlobal, nullptr, 1,
                           (void *)&emlrtExceptionBridge, "UTF-8", true);
  return emlrtRootTLSGlobal;
}
