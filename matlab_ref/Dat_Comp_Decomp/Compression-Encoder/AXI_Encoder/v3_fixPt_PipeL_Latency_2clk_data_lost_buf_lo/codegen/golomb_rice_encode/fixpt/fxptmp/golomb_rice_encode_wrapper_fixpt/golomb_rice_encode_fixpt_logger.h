#pragma once

#include "golomb_rice_encode_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_golomb_rice_encode_fixpt_logg();

namespace coder {
void b_golomb_rice_encode_fixpt_logg(const emlrtStack &sp, uint8_T varargin_1,
                                     uint8_T varargin_2, uint8_T varargin_3,
                                     uint16_T varargin_4, boolean_T varargin_5,
                                     boolean_T varargin_6, uint32_T varargin_7,
                                     boolean_T varargin_8,
                                     boolean_T varargin_9);

void golomb_rice_encode_fixpt_logger(const emlrtStack *sp,
                                     struct0_T *loggedData);

} // namespace coder
void k_in_TB_logger_emx_free();

void k_in_TB_logger_emx_init();

void k_in_TB_logger_init();

void q_in_TB_logger_emx_free();

void q_in_TB_logger_emx_init();

void q_in_TB_logger_init();

void r_in_TB_logger_emx_free();

void r_in_TB_logger_emx_init();

void r_in_TB_logger_init();

void reset_TB_logger_emx_free();

void reset_TB_logger_emx_init();

void reset_TB_logger_init();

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

void u_in_TB_logger_emx_free();

void u_in_TB_logger_emx_init();

void u_in_TB_logger_init();
