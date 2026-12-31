#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_stage_b_predictor_qr_fixpt_lo(const mxArray **plhs);

void d_stage_b_predictor_qr_wrapper_(const mxArray *const prhs[2], int32_T nlhs,
                                     const mxArray *plhs[7]);
