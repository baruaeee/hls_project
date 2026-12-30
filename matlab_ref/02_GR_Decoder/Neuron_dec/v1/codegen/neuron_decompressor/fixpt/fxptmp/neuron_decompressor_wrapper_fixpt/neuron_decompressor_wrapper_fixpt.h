#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void neuron_decompressor_wrapper_fixpt(const emlrtStack *sp, real_T residual_in,
                                       real_T predicted_in, boolean_T reset,
                                       real_T *x_rec, real_T *predicted);
