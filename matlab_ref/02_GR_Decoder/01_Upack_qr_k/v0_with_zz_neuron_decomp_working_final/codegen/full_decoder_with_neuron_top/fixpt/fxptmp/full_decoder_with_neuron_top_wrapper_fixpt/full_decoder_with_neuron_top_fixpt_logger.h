#pragma once

#include "full_decoder_with_neuron_top_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_saw_tlast_out_TB_logger_emx_f();

void c_saw_tlast_out_TB_logger_emx_i();

namespace coder {
void full_decoder_with_neuron_top_fixpt_logger(const emlrtStack *sp,
                                               struct0_T *loggedData);

void h_full_decoder_with_neuron_top_(const emlrtStack &sp, uint32_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     int16_T varargin_4, boolean_T varargin_5,
                                     int16_T varargin_6, int16_T varargin_7,
                                     boolean_T varargin_8, boolean_T varargin_9,
                                     boolean_T varargin_10);

} // namespace coder
void e_full_decoder_with_neuron_top_();

void pred_in_TB_logger_emx_free();

void pred_in_TB_logger_emx_init();

void pred_in_TB_logger_init();

void pred_out_TB_logger_emx_free();

void pred_out_TB_logger_emx_init();

void pred_out_TB_logger_init();

void reset_TB_logger_emx_free();

void reset_TB_logger_emx_init();

void reset_TB_logger_init();

void saw_tlast_out_TB_logger_init();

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

void x_rec_out_TB_logger_emx_free();

void x_rec_out_TB_logger_emx_init();

void x_rec_out_TB_logger_init();

void x_valid_TB_logger_emx_free();

void x_valid_TB_logger_emx_init();

void x_valid_TB_logger_init();
