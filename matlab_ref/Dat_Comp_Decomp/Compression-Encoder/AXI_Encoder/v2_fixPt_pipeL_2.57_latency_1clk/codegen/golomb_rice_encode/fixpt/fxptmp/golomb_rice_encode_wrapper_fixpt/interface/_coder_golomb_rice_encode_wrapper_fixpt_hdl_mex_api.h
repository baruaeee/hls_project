#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_golomb_rice_encode_fixpt_logg(const mxArray **plhs);

void d_golomb_rice_encode_wrapper_fi(const mxArray *const prhs[6], int32_T nlhs,
                                     const mxArray *plhs[3]);
