#pragma once

#include "neuron_decompressor_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_neuron_decompressor_fixpt_log();

namespace coder {
void e_neuron_decompressor_fixpt_log(const emlrtStack &sp, int16_T varargin_1,
                                     int16_T varargin_2, boolean_T varargin_3,
                                     int16_T varargin_4, int16_T varargin_5);

void neuron_decompressor_fixpt_logger(const emlrtStack *sp,
                                      struct0_T *loggedData);

} // namespace coder
void predicted_TB_logger_emx_free();

void predicted_TB_logger_emx_init();

void predicted_TB_logger_init();

void predicted_in_TB_logger_emx_free();

void predicted_in_TB_logger_emx_init();

void predicted_in_TB_logger_init();

void reset_TB_logger_emx_free();

void reset_TB_logger_emx_init();

void reset_TB_logger_init();

void residual_in_TB_logger_emx_free();

void residual_in_TB_logger_emx_init();

void residual_in_TB_logger_init();

void x_rec_TB_logger_emx_free();

void x_rec_TB_logger_emx_init();

void x_rec_TB_logger_init();
