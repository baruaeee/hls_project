#pragma once

#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_types.h"
#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_is_escape_out_TB_logger_emx_f();

void c_is_escape_out_TB_logger_emx_i();

namespace coder {
void axi_golomb_rice_unpack_fixpt_logger(const emlrtStack *sp,
                                         struct0_T *loggedData);

void f_axi_golomb_rice_unpack_fixpt_(const emlrtStack &sp, uint32_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     uint8_T varargin_4, boolean_T varargin_5,
                                     uint8_T varargin_6, uint8_T varargin_7,
                                     uint16_T varargin_8, boolean_T varargin_9,
                                     boolean_T varargin_10,
                                     boolean_T varargin_11,
                                     boolean_T varargin_12);

} // namespace coder
void d_axi_golomb_rice_unpack_fixpt_();

void is_escape_out_TB_logger_init();

void k_in_TB_logger_emx_free();

void k_in_TB_logger_emx_init();

void k_in_TB_logger_init();

void last_out_TB_logger_emx_free();

void last_out_TB_logger_emx_init();

void last_out_TB_logger_init();

void q_out_TB_logger_emx_free();

void q_out_TB_logger_emx_init();

void q_out_TB_logger_init();

void r_out_TB_logger_emx_free();

void r_out_TB_logger_emx_init();

void r_out_TB_logger_init();

void reset_rsvd_TB_logger_emx_free();

void reset_rsvd_TB_logger_emx_init();

void reset_rsvd_TB_logger_init();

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

void u_esc_out_TB_logger_emx_free();

void u_esc_out_TB_logger_emx_init();

void u_esc_out_TB_logger_init();

void valid_out_TB_logger_emx_free();

void valid_out_TB_logger_emx_init();

void valid_out_TB_logger_init();
