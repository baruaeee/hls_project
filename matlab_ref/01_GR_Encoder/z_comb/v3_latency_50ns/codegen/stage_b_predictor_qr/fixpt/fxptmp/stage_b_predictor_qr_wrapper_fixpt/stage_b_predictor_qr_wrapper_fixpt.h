#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void stage_b_predictor_qr_wrapper_fixpt(const emlrtStack *sp, real_T x_in,
                                        boolean_T reset, real_T *residual,
                                        uint16_T *u_out, uint8_T *k_out,
                                        uint8_T *q_out, uint16_T *r_out,
                                        boolean_T *escape_out,
                                        real_T *predicted);
