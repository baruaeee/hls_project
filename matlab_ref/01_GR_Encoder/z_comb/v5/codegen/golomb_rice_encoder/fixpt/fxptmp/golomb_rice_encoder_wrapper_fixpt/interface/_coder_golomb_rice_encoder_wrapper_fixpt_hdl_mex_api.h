#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_golomb_rice_encoder_fixpt_log(const mxArray **plhs);

void d_golomb_rice_encoder_wrapper_f(const mxArray *const prhs[3], int32_T nlhs,
                                     const mxArray *plhs[10]);
