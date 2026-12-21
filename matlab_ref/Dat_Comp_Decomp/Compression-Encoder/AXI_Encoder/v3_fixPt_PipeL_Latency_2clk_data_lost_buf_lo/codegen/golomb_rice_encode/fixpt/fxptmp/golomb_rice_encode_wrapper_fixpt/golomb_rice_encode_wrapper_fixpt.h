#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void golomb_rice_encode_wrapper_fixpt(const emlrtStack *sp, uint8_T q_in,
                                      uint8_T r_in, uint8_T k_in, uint16_T u_in,
                                      boolean_T tlast_in, boolean_T reset,
                                      uint32_T *tdata_out,
                                      boolean_T *tvalid_out,
                                      boolean_T *tlast_out);
