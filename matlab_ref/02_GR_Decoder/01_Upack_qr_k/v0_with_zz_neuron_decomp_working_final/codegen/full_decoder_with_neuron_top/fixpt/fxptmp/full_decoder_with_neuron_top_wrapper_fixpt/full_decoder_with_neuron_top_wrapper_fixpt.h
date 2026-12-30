#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void full_decoder_with_neuron_top_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, real_T pred_in, boolean_T reset, int16_T *x_rec_out,
    real_T *pred_out, boolean_T *x_valid, boolean_T *tready_out,
    boolean_T *saw_tlast_out);
