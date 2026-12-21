#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void axi_golomb_rice_unpack_fast_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset, uint32_T *u_rec,
    boolean_T *u_valid, boolean_T *tready_out, boolean_T *saw_tlast);
