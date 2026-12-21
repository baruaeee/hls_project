#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_terminate.h"
#include "_coder_axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_mex.h"
#include "axi_golomb_rice_unpack_fixpt_logger.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static void c_k_in_TB_logger_emx_free_dtor_(void *r);

static void c_last_out_TB_logger_emx_free_d(void *r);

static void c_q_out_TB_logger_emx_free_dtor(void *r);

static void c_r_out_TB_logger_emx_free_dtor(void *r);

static void c_reset_rsvd_TB_logger_emx_free(void *r);

static void c_tdata_in_TB_logger_emx_free_d(void *r);

static void c_tlast_in_TB_logger_emx_free_d(void *r);

static void c_tready_out_TB_logger_emx_free(void *r);

static void c_tvalid_in_TB_logger_emx_free_(void *r);

static void c_u_esc_out_TB_logger_emx_free_(void *r);

static void c_valid_out_TB_logger_emx_free_(void *r);

static void d_is_escape_out_TB_logger_emx_f(void *r);

static void emlrtExitTimeCleanupDtorFcn(void *r);

static void c_k_in_TB_logger_emx_free_dtor_(void *r)
{
  k_in_TB_logger_emx_free();
}

static void c_last_out_TB_logger_emx_free_d(void *r)
{
  last_out_TB_logger_emx_free();
}

static void c_q_out_TB_logger_emx_free_dtor(void *r)
{
  q_out_TB_logger_emx_free();
}

static void c_r_out_TB_logger_emx_free_dtor(void *r)
{
  r_out_TB_logger_emx_free();
}

static void c_reset_rsvd_TB_logger_emx_free(void *r)
{
  reset_rsvd_TB_logger_emx_free();
}

static void c_tdata_in_TB_logger_emx_free_d(void *r)
{
  tdata_in_TB_logger_emx_free();
}

static void c_tlast_in_TB_logger_emx_free_d(void *r)
{
  tlast_in_TB_logger_emx_free();
}

static void c_tready_out_TB_logger_emx_free(void *r)
{
  tready_out_TB_logger_emx_free();
}

static void c_tvalid_in_TB_logger_emx_free_(void *r)
{
  tvalid_in_TB_logger_emx_free();
}

static void c_u_esc_out_TB_logger_emx_free_(void *r)
{
  u_esc_out_TB_logger_emx_free();
}

static void c_valid_out_TB_logger_emx_free_(void *r)
{
  valid_out_TB_logger_emx_free();
}

static void d_is_escape_out_TB_logger_emx_f(void *r)
{
  c_is_escape_out_TB_logger_emx_f();
}

static void emlrtExitTimeCleanupDtorFcn(void *r)
{
  emlrtExitTimeCleanup(&emlrtContextGlobal);
}

void axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_atexit()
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
                                      (void *)&c_tdata_in_TB_logger_emx_free_d,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tvalid_in_TB_logger_emx_free_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tlast_in_TB_logger_emx_free_d,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_k_in_TB_logger_emx_free_dtor_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_reset_rsvd_TB_logger_emx_free,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_q_out_TB_logger_emx_free_dtor,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_r_out_TB_logger_emx_free_dtor,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_u_esc_out_TB_logger_emx_free_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&d_is_escape_out_TB_logger_emx_f,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_valid_out_TB_logger_emx_free_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_last_out_TB_logger_emx_free_d,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tready_out_TB_logger_emx_free,
                                      nullptr, nullptr, nullptr);
    tdata_in_TB_logger_emx_free();
    tvalid_in_TB_logger_emx_free();
    tlast_in_TB_logger_emx_free();
    k_in_TB_logger_emx_free();
    reset_rsvd_TB_logger_emx_free();
    q_out_TB_logger_emx_free();
    r_out_TB_logger_emx_free();
    u_esc_out_TB_logger_emx_free();
    c_is_escape_out_TB_logger_emx_f();
    valid_out_TB_logger_emx_free();
    last_out_TB_logger_emx_free();
    tready_out_TB_logger_emx_free();
    emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
    emlrtExitTimeCleanup(&emlrtContextGlobal);
    emlrtDestroyArray(&eml_mx);
    emlrtDestroyArray(&b_eml_mx);
    emlrtDestroyArray(&c_eml_mx);
    emlrtDestroyArray(&d_eml_mx);
    emlrtDestroyArray(&e_eml_mx);
  } catch (...) {
    emlrtCleanupOnException((emlrtCTX *)emlrtRootTLSGlobal);
    throw;
  }
}

void axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_terminate()
{
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
}
