#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_neuron_decompressor_fixpt_log(const mxArray **plhs);

void d_neuron_decompressor_wrapper_f(const mxArray *const prhs[3], int32_T nlhs,
                                     const mxArray *plhs[2]);
