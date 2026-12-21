#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_axi_golomb_rice_unpack_fast_w(const mxArray *const prhs[5], int32_T nlhs,
                                     const mxArray *plhs[4]);

void e_axi_golomb_rice_unpack_fast_f(const mxArray **plhs);
