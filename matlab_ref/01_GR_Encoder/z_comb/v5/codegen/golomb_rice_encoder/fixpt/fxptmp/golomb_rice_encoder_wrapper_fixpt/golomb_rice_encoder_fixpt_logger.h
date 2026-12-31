#pragma once

#include "golomb_rice_encoder_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_golomb_rice_encoder_fixpt_log();

namespace coder {
void e_golomb_rice_encoder_fixpt_log(const emlrtStack &sp, int16_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     uint32_T varargin_4, boolean_T varargin_5,
                                     boolean_T varargin_6, int16_T varargin_7,
                                     uint16_T varargin_8, uint8_T varargin_9,
                                     uint8_T varargin_10, uint8_T varargin_11,
                                     int16_T varargin_12,
                                     boolean_T varargin_13);

void golomb_rice_encoder_fixpt_logger(const emlrtStack *sp,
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

void tdata_out_TB_logger_emx_free();

void tdata_out_TB_logger_emx_init();

void tdata_out_TB_logger_init();

void tlast_in_TB_logger_emx_free();

void tlast_in_TB_logger_emx_init();

void tlast_in_TB_logger_init();

void tlast_out_TB_logger_emx_free();

void tlast_out_TB_logger_emx_init();

void tlast_out_TB_logger_init();

void tvalid_out_TB_logger_emx_free();

void tvalid_out_TB_logger_emx_init();

void tvalid_out_TB_logger_init();

void u_out_TB_logger_emx_free();

void u_out_TB_logger_emx_init();

void u_out_TB_logger_init();

void x_in_TB_logger_emx_free();

void x_in_TB_logger_emx_init();

void x_in_TB_logger_init();
