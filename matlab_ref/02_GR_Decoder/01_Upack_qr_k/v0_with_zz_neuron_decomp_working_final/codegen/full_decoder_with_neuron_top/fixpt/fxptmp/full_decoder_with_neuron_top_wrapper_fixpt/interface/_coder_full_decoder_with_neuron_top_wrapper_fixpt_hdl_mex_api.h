#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void f_full_decoder_with_neuron_top_(const mxArray *const prhs[5], int32_T nlhs,
                                     const mxArray *plhs[5]);

void g_full_decoder_with_neuron_top_(const mxArray **plhs);
