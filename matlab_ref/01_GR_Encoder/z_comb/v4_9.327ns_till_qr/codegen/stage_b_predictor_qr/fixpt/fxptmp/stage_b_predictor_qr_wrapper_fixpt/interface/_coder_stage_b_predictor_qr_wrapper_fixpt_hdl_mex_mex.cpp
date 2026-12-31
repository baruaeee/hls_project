#include "_coder_stage_b_predictor_qr_wrapper_fixpt_hdl_mex_mex.h"
#include "_coder_stage_b_predictor_qr_wrapper_fixpt_hdl_mex_api.h"
#include "rt_nonfinite.h"
#include "stage_b_predictor_qr_fixpt_logger.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_data.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_initialize.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_terminate.h"
#include "omp.h"
#include <stdexcept>

void emlrtExceptionBridge();
void emlrtExceptionBridge()
{
  throw std::runtime_error("");
}
void mexFunction(int32_T nlhs, mxArray *plhs[], int32_T nrhs,
                 const mxArray *prhs[])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  const char_T *entryPointTemplateNames[2]{"stage_b_predictor_qr_wrapper_fixpt",
                                           "stage_b_predictor_qr_fixpt_logger"};
  mexAtExit(&stage_b_predictor_qr_wrapper_fixpt_hdl_mex_atexit);
  emlrtLoadMATLABLibrary("sys/os/glnxa64/libiomp5.so");

  omp_init_lock(&emlrtLockGlobal);
  omp_init_nest_lock(
      &stage_b_predictor_qr_wrapper_fixpt_hdl_mex_nestLockGlobal);
  stage_b_predictor_qr_wrapper_fixpt_hdl_mex_initialize();
  st.tls = emlrtRootTLSGlobal;
  try {
    switch (emlrtGetEntryPointIndexR2016a(
        &st, nrhs, &prhs[0], (const char_T **)&entryPointTemplateNames[0], 2)) {
    case 0:
      stage_b_predictor_qr_wrapper_fixpt_mexFunction(nlhs, plhs, nrhs - 1,
                                                     &prhs[1]);
      break;
    case 1:
      stage_b_predictor_qr_fixpt_logger_mexFunction(nlhs, plhs, nrhs - 1);
      break;
    }
    stage_b_predictor_qr_wrapper_fixpt_hdl_mex_terminate();
    omp_destroy_lock(&emlrtLockGlobal);
    omp_destroy_nest_lock(
        &stage_b_predictor_qr_wrapper_fixpt_hdl_mex_nestLockGlobal);
  } catch (...) {
    omp_destroy_lock(&emlrtLockGlobal);
    omp_destroy_nest_lock(
        &stage_b_predictor_qr_wrapper_fixpt_hdl_mex_nestLockGlobal);
    emlrtReportParallelRunTimeError(&st);
    emlrtCleanupOnException((emlrtCTX *)emlrtRootTLSGlobal);
    throw;
  }
}

emlrtCTX mexFunctionCreateRootTLS()
{
  emlrtCreateRootTLSR2022a(&emlrtRootTLSGlobal, &emlrtContextGlobal,
                           &emlrtLockerFunction, omp_get_num_procs(),
                           (void *)&emlrtExceptionBridge, "UTF-8", true);
  return emlrtRootTLSGlobal;
}

void stage_b_predictor_qr_fixpt_logger_mexFunction(int32_T nlhs,
                                                   mxArray *plhs[1],
                                                   int32_T nrhs)
{
  emlrtStack st{nullptr, nullptr, nullptr};
  const mxArray *outputs;
  st.tls = emlrtRootTLSGlobal;

  if (nrhs != 0) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:WrongNumberOfInputs", 5, 12, 0, 4,
                        33, "stage_b_predictor_qr_fixpt_logger");
  }
  if (nlhs > 1) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:TooManyOutputArguments", 3, 4, 33,
                        "stage_b_predictor_qr_fixpt_logger");
  }

  d_stage_b_predictor_qr_fixpt_lo(&outputs);

  emlrtReturnArrays(1, &plhs[0], &outputs);
}

void stage_b_predictor_qr_wrapper_fixpt_mexFunction(int32_T nlhs,
                                                    mxArray *plhs[7],
                                                    int32_T nrhs,
                                                    const mxArray *prhs[2])
{
  emlrtStack st{nullptr, nullptr, nullptr};
  const mxArray *outputs[7];
  int32_T i;
  st.tls = emlrtRootTLSGlobal;

  if (nrhs != 2) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:WrongNumberOfInputs", 5, 12, 2, 4,
                        34, "stage_b_predictor_qr_wrapper_fixpt");
  }
  if (nlhs > 7) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:TooManyOutputArguments", 3, 4, 34,
                        "stage_b_predictor_qr_wrapper_fixpt");
  }

  d_stage_b_predictor_qr_wrapper_(prhs, nlhs, outputs);

  if (nlhs < 1) {
    i = 1;
  } else {
    i = nlhs;
  }
  emlrtReturnArrays(i, &plhs[0], &outputs[0]);
}
