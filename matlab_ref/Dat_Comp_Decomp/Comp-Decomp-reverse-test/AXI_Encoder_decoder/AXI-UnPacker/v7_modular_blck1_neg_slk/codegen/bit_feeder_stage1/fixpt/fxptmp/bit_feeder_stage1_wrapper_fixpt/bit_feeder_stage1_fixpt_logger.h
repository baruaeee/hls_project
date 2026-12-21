#pragma once

#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void avail_out_TB_logger_emx_free();

void avail_out_TB_logger_emx_init();

void avail_out_TB_logger_init();

void c_bit_feeder_stage1_fixpt_logge();

void c_consume_valid_TB_logger_emx_f();

void c_consume_valid_TB_logger_emx_i();

void c_end_of_stream_TB_logger_emx_f();

void c_end_of_stream_TB_logger_emx_i();

void c_msb_window_32_TB_logger_emx_f();

void c_msb_window_32_TB_logger_emx_i();

namespace coder {
void b_bit_feeder_stage1_fixpt_logge(const emlrtStack &sp, uint32_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     uint8_T varargin_4, boolean_T varargin_5,
                                     boolean_T varargin_6, uint32_T varargin_7,
                                     uint8_T varargin_8, boolean_T varargin_9,
                                     boolean_T varargin_10);

void bit_feeder_stage1_fixpt_logger(const emlrtStack *sp,
                                    struct0_T *loggedData);

} // namespace coder
void consume_bits_TB_logger_emx_free();

void consume_bits_TB_logger_emx_init();

void consume_bits_TB_logger_init();

void consume_valid_TB_logger_init();

void end_of_stream_TB_logger_init();

void msb_window_32_TB_logger_init();

void reset_TB_logger_emx_free();

void reset_TB_logger_emx_init();

void reset_TB_logger_init();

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
