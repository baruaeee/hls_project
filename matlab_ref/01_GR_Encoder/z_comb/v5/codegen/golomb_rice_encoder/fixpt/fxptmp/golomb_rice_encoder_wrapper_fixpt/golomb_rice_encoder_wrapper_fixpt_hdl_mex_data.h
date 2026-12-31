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
extern boolean_T buf_hi_not_empty;
extern boolean_T initialized_not_empty;
extern const mxArray *eml_mx;
extern const mxArray *b_eml_mx;
extern const mxArray *c_eml_mx;
extern const mxArray *d_eml_mx;
extern const mxArray *e_eml_mx;
extern const mxArray *f_eml_mx;
extern emlrtContext emlrtContextGlobal;
extern emlrtRSInfo hb_emlrtRSI;
extern emlrtRSInfo ib_emlrtRSI;
extern emlrtRSInfo jb_emlrtRSI;
extern emlrtRSInfo kb_emlrtRSI;
extern emlrtRSInfo lb_emlrtRSI;
extern emlrtRSInfo mb_emlrtRSI;
extern emlrtRSInfo nb_emlrtRSI;
extern emlrtRSInfo ob_emlrtRSI;
extern omp_lock_t emlrtLockGlobal;
extern omp_nest_lock_t golomb_rice_encoder_wrapper_fixpt_hdl_mex_nestLockGlobal;
extern emlrtRTEInfo f_emlrtRTEI;
extern emlrtRTEInfo g_emlrtRTEI;
extern emlrtRTEInfo h_emlrtRTEI;
