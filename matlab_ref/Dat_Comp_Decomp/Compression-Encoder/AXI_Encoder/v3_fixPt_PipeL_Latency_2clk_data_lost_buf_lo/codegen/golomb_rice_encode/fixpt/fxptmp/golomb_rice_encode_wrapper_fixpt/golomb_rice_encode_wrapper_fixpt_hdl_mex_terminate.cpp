#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_terminate.h"
#include "_coder_golomb_rice_encode_wrapper_fixpt_hdl_mex_mex.h"
#include "golomb_rice_encode_fixpt_logger.h"
#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static void c_k_in_TB_logger_emx_free_dtor_(void *r);

static void c_q_in_TB_logger_emx_free_dtor_(void *r);

static void c_r_in_TB_logger_emx_free_dtor_(void *r);

static void c_reset_TB_logger_emx_free_dtor(void *r);

static void c_tdata_out_TB_logger_emx_free_(void *r);

static void c_tlast_in_TB_logger_emx_free_d(void *r);

static void c_tlast_out_TB_logger_emx_free_(void *r);

static void c_tvalid_out_TB_logger_emx_free(void *r);

static void c_u_in_TB_logger_emx_free_dtor_(void *r);

static void emlrtExitTimeCleanupDtorFcn(void *r);

static void c_k_in_TB_logger_emx_free_dtor_(void *r)
{
  k_in_TB_logger_emx_free();
}

static void c_q_in_TB_logger_emx_free_dtor_(void *r)
{
  q_in_TB_logger_emx_free();
}

static void c_r_in_TB_logger_emx_free_dtor_(void *r)
{
  r_in_TB_logger_emx_free();
}

static void c_reset_TB_logger_emx_free_dtor(void *r)
{
  reset_TB_logger_emx_free();
}

static void c_tdata_out_TB_logger_emx_free_(void *r)
{
  tdata_out_TB_logger_emx_free();
}

static void c_tlast_in_TB_logger_emx_free_d(void *r)
{
  tlast_in_TB_logger_emx_free();
}

static void c_tlast_out_TB_logger_emx_free_(void *r)
{
  tlast_out_TB_logger_emx_free();
}

static void c_tvalid_out_TB_logger_emx_free(void *r)
{
  tvalid_out_TB_logger_emx_free();
}

static void c_u_in_TB_logger_emx_free_dtor_(void *r)
{
  u_in_TB_logger_emx_free();
}

static void emlrtExitTimeCleanupDtorFcn(void *r)
{
  emlrtExitTimeCleanup(&emlrtContextGlobal);
}

void golomb_rice_encode_wrapper_fixpt_hdl_mex_atexit()
{
  emlrtStack st{nullptr, nullptr, nullptr};
  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  try {
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&emlrtExitTimeCleanupDtorFcn,
                                      nullptr, nullptr, nullptr);
    emlrtEnterRtStackR2012b(&st);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_q_in_TB_logger_emx_free_dtor_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_r_in_TB_logger_emx_free_dtor_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_k_in_TB_logger_emx_free_dtor_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_u_in_TB_logger_emx_free_dtor_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tlast_in_TB_logger_emx_free_d,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_reset_TB_logger_emx_free_dtor,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tdata_out_TB_logger_emx_free_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tvalid_out_TB_logger_emx_free,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tlast_out_TB_logger_emx_free_,
                                      nullptr, nullptr, nullptr);
    q_in_TB_logger_emx_free();
    r_in_TB_logger_emx_free();
    k_in_TB_logger_emx_free();
    u_in_TB_logger_emx_free();
    tlast_in_TB_logger_emx_free();
    reset_TB_logger_emx_free();
    tdata_out_TB_logger_emx_free();
    tvalid_out_TB_logger_emx_free();
    tlast_out_TB_logger_emx_free();
    emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
    emlrtExitTimeCleanup(&emlrtContextGlobal);
    emlrtDestroyArray(&eml_mx);
    emlrtDestroyArray(&b_eml_mx);
    emlrtDestroyArray(&c_eml_mx);
    emlrtDestroyArray(&d_eml_mx);
    emlrtDestroyArray(&e_eml_mx);
    emlrtDestroyArray(&f_eml_mx);
  } catch (...) {
    emlrtCleanupOnException((emlrtCTX *)emlrtRootTLSGlobal);
    throw;
  }
}

void golomb_rice_encode_wrapper_fixpt_hdl_mex_terminate()
{
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
}
