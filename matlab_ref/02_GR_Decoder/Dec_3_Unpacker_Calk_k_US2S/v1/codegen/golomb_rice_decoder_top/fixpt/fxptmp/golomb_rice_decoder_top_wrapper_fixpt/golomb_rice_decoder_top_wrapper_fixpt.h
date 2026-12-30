#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void golomb_rice_decoder_top_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, boolean_T reset, int16_T *e_rec, uint16_T *u_rec,
    boolean_T *u_valid, boolean_T *tready_out, boolean_T *saw_tlast,
    uint8_T *k_used);
