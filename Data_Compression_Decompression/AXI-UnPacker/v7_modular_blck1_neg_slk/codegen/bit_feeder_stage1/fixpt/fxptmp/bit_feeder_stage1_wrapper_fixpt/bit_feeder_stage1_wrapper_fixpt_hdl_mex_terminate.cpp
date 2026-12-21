#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_terminate.h"
#include "_coder_bit_feeder_stage1_wrapper_fixpt_hdl_mex_mex.h"
#include "bit_feeder_stage1_fixpt_logger.h"
#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static void b_consume_bits_TB_logger_emx_fr(void *r);

static void c_avail_out_TB_logger_emx_free_(void *r);

static void c_reset_TB_logger_emx_free_dtor(void *r);

static void c_tdata_in_TB_logger_emx_free_d(void *r);

static void c_tlast_in_TB_logger_emx_free_d(void *r);

static void c_tready_out_TB_logger_emx_free(void *r);

static void c_tvalid_in_TB_logger_emx_free_(void *r);

static void d_consume_valid_TB_logger_emx_f(void *r);

static void d_end_of_stream_TB_logger_emx_f(void *r);

static void d_msb_window_32_TB_logger_emx_f(void *r);

static void emlrtExitTimeCleanupDtorFcn(void *r);

static void b_consume_bits_TB_logger_emx_fr(void *r)
{
  consume_bits_TB_logger_emx_free();
}

static void c_avail_out_TB_logger_emx_free_(void *r)
{
  avail_out_TB_logger_emx_free();
}

static void c_reset_TB_logger_emx_free_dtor(void *r)
{
  reset_TB_logger_emx_free();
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

static void d_consume_valid_TB_logger_emx_f(void *r)
{
  c_consume_valid_TB_logger_emx_f();
}

static void d_end_of_stream_TB_logger_emx_f(void *r)
{
  c_end_of_stream_TB_logger_emx_f();
}

static void d_msb_window_32_TB_logger_emx_f(void *r)
{
  c_msb_window_32_TB_logger_emx_f();
}

static void emlrtExitTimeCleanupDtorFcn(void *r)
{
  emlrtExitTimeCleanup(&emlrtContextGlobal);
}

void bit_feeder_stage1_wrapper_fixpt_hdl_mex_atexit()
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
                                      (void *)&b_consume_bits_TB_logger_emx_fr,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&d_consume_valid_TB_logger_emx_f,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_reset_TB_logger_emx_free_dtor,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&d_msb_window_32_TB_logger_emx_f,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_avail_out_TB_logger_emx_free_,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&c_tready_out_TB_logger_emx_free,
                                      nullptr, nullptr, nullptr);
    emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                      (void *)&d_end_of_stream_TB_logger_emx_f,
                                      nullptr, nullptr, nullptr);
    tdata_in_TB_logger_emx_free();
    tvalid_in_TB_logger_emx_free();
    tlast_in_TB_logger_emx_free();
    consume_bits_TB_logger_emx_free();
    c_consume_valid_TB_logger_emx_f();
    reset_TB_logger_emx_free();
    c_msb_window_32_TB_logger_emx_f();
    avail_out_TB_logger_emx_free();
    tready_out_TB_logger_emx_free();
    c_end_of_stream_TB_logger_emx_f();
    emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
    emlrtExitTimeCleanup(&emlrtContextGlobal);
    emlrtDestroyArray(&eml_mx);
    emlrtDestroyArray(&b_eml_mx);
    emlrtDestroyArray(&c_eml_mx);
    emlrtDestroyArray(&d_eml_mx);
  } catch (...) {
    emlrtCleanupOnException((emlrtCTX *)emlrtRootTLSGlobal);
    throw;
  }
}

void bit_feeder_stage1_wrapper_fixpt_hdl_mex_terminate()
{
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
}
