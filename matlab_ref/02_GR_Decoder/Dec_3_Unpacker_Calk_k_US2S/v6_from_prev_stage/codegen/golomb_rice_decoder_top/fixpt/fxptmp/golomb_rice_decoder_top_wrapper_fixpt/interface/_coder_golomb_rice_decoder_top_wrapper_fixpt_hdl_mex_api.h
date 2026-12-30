#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_golomb_rice_decoder_top_wrapp(const mxArray *const prhs[4], int32_T nlhs,
                                     const mxArray *plhs[5]);

void e_golomb_rice_decoder_top_fixpt(const mxArray **plhs);
