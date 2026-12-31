#pragma once

#include "rtwtypes.h"
#include "stage_b_predictor_qr_wrapper_fixpt_hdl_mex_types.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_stage_b_predictor_qr_fixpt_lo();

namespace coder {
void e_stage_b_predictor_qr_fixpt_lo(const emlrtStack &sp, int16_T varargin_1,
                                     boolean_T varargin_2, int16_T varargin_3,
                                     uint16_T varargin_4, uint8_T varargin_5,
                                     uint8_T varargin_6, uint8_T varargin_7,
                                     int16_T varargin_8, boolean_T varargin_9);

void stage_b_predictor_qr_fixpt_logger(const emlrtStack *sp,
                                       struct0_T *loggedData);

} // namespace coder
emlrtCTX emlrtGetRootTLSGlobal();

void emlrtLockerFunction(EmlrtLockeeFunction aLockee, emlrtConstCTX aTLS,
                         void *aData);

void esc_out_TB_logger_emx_free();

void esc_out_TB_logger_emx_init();

void esc_out_TB_logger_init();

void k_out_TB_logger_emx_free();

void k_out_TB_logger_emx_init();

void k_out_TB_logger_init();

void predicted_TB_logger_emx_free();

void predicted_TB_logger_emx_init();

void predicted_TB_logger_init();

void q_out_TB_logger_emx_free();

void q_out_TB_logger_emx_init();

void q_out_TB_logger_init();

void r_out_TB_logger_emx_free();

void r_out_TB_logger_emx_init();

void r_out_TB_logger_init();

void reset_TB_logger_emx_free();

void reset_TB_logger_emx_init();

void reset_TB_logger_init();

void residual_TB_logger_emx_free();

void residual_TB_logger_emx_init();

void residual_TB_logger_init();

void u_out_TB_logger_emx_free();

void u_out_TB_logger_emx_init();

void u_out_TB_logger_init();

void x_in_TB_logger_emx_free();

void x_in_TB_logger_emx_init();

void x_in_TB_logger_init();
