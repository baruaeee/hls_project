#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void full_decoder_with_neuron_top_fixpt_logger_mexFunction(int32_T nlhs,
                                                           mxArray *plhs[1],
                                                           int32_T nrhs);

void full_decoder_with_neuron_top_wrapper_fixpt_mexFunction(
    int32_T nlhs, mxArray *plhs[5], int32_T nrhs, const mxArray *prhs[5]);

MEXFUNCTION_LINKAGE void mexFunction(int32_T nlhs, mxArray *plhs[],
                                     int32_T nrhs, const mxArray *prhs[]);

emlrtCTX mexFunctionCreateRootTLS();
