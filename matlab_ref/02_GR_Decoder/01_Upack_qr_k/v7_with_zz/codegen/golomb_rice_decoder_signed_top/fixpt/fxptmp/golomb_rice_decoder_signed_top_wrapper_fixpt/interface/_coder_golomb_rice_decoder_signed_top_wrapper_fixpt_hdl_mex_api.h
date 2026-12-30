#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void f_golomb_rice_decoder_signed_to(const mxArray *const prhs[4], int32_T nlhs,
                                     const mxArray *plhs[4]);

void g_golomb_rice_decoder_signed_to(const mxArray **plhs);
