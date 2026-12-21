#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_bit_feeder_stage1_fixpt_logge(const mxArray **plhs);

void d_bit_feeder_stage1_wrapper_fix(const mxArray *const prhs[6], int32_T nlhs,
                                     const mxArray *plhs[4]);
