#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include "omp.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern emlrtCTX emlrtRootTLSGlobal;
extern boolean_T initialized_not_empty;
extern const mxArray *eml_mx;
extern const mxArray *b_eml_mx;
extern const mxArray *c_eml_mx;
extern emlrtContext emlrtContextGlobal;
extern omp_lock_t emlrtLockGlobal;
extern omp_nest_lock_t calc_rice_k_wrapper_fixpt_hdl_mex_nestLockGlobal;
