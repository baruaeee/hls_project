#pragma once

#include "rtwtypes.h"
#include "unsigned_to_signed_wrapper_fixpt_hdl_mex_types.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_unsigned_to_signed_fixpt_logg();

namespace coder {
void b_unsigned_to_signed_fixpt_logg(const emlrtStack &sp, uint16_T varargin_1,
                                     int16_T varargin_2);

void unsigned_to_signed_fixpt_logger(const emlrtStack *sp,
                                     struct0_T *loggedData);

} // namespace coder
void e_out_TB_logger_emx_free();

void e_out_TB_logger_emx_init();

void e_out_TB_logger_init();

void u_in_TB_logger_emx_free();

void u_in_TB_logger_emx_init();

void u_in_TB_logger_init();
