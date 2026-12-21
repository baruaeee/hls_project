#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void axi_golomb_rice_unpack_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset_rsvd, uint8_T *q_out,
    uint8_T *r_out, uint16_T *u_esc_out, boolean_T *is_escape_out,
    boolean_T *valid_out, boolean_T *last_out, boolean_T *tready_out);
