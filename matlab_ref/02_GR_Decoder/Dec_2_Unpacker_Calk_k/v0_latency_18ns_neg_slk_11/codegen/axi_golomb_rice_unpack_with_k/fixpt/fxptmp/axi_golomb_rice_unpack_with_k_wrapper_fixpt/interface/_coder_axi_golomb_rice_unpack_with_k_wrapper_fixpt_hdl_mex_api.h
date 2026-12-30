#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void f_axi_golomb_rice_unpack_with_k(const mxArray *const prhs[4], int32_T nlhs,
                                     const mxArray *plhs[5]);

void g_axi_golomb_rice_unpack_with_k(const mxArray **plhs);
