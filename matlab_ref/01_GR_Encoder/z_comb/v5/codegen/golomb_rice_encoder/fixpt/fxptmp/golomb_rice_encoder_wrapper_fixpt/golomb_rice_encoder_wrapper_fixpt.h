#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void golomb_rice_encoder_wrapper_fixpt(
    const emlrtStack *sp, real_T x_in, boolean_T tlast_in, boolean_T reset,
    uint32_T *tdata_out, boolean_T *tvalid_out, boolean_T *tlast_out,
    real_T *residual, uint16_T *u_out, uint8_T *k_out, uint16_T *q_out,
    uint16_T *r_out, real_T *predicted, boolean_T *esc_out);
