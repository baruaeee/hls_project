#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void axi_golomb_rice_unpack_fixpt_logger_mexFunction(int32_T nlhs,
                                                     mxArray *plhs[1],
                                                     int32_T nrhs);

void axi_golomb_rice_unpack_wrapper_fixpt_mexFunction(int32_T nlhs,
                                                      mxArray *plhs[7],
                                                      int32_T nrhs,
                                                      const mxArray *prhs[5]);

MEXFUNCTION_LINKAGE void mexFunction(int32_T nlhs, mxArray *plhs[],
                                     int32_T nrhs, const mxArray *prhs[]);

emlrtCTX mexFunctionCreateRootTLS();
