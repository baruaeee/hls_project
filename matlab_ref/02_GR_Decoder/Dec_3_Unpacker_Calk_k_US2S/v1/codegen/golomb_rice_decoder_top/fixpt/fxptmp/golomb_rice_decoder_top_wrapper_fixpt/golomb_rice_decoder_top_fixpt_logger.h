#pragma once

#include "golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace coder {
void f_golomb_rice_decoder_top_fixpt(const emlrtStack &sp, uint32_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     boolean_T varargin_4, int16_T varargin_5,
                                     uint16_T varargin_6, boolean_T varargin_7,
                                     boolean_T varargin_8, boolean_T varargin_9,
                                     uint8_T varargin_10);

void golomb_rice_decoder_top_fixpt_logger(const emlrtStack *sp,
                                          struct0_T *loggedData);

} // namespace coder
void d_golomb_rice_decoder_top_fixpt();

void e_rec_TB_logger_emx_free();

void e_rec_TB_logger_emx_init();

void e_rec_TB_logger_init();

void k_used_TB_logger_emx_free();

void k_used_TB_logger_emx_init();

void k_used_TB_logger_init();

void reset_TB_logger_emx_free();

void reset_TB_logger_emx_init();

void reset_TB_logger_init();

void saw_tlast_TB_logger_emx_free();

void saw_tlast_TB_logger_emx_init();

void saw_tlast_TB_logger_init();

void tdata_in_TB_logger_emx_free();

void tdata_in_TB_logger_emx_init();

void tdata_in_TB_logger_init();

void tlast_in_TB_logger_emx_free();

void tlast_in_TB_logger_emx_init();

void tlast_in_TB_logger_init();

void tready_out_TB_logger_emx_free();

void tready_out_TB_logger_emx_init();

void tready_out_TB_logger_init();

void tvalid_in_TB_logger_emx_free();

void tvalid_in_TB_logger_emx_init();

void tvalid_in_TB_logger_init();

void u_rec_TB_logger_emx_free();

void u_rec_TB_logger_emx_init();

void u_rec_TB_logger_init();

void u_valid_TB_logger_emx_free();

void u_valid_TB_logger_emx_init();

void u_valid_TB_logger_init();
