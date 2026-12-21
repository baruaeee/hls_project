#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void bit_feeder_stage1_wrapper_fixpt(const emlrtStack *sp, uint32_T tdata_in,
                                     boolean_T tvalid_in, boolean_T tlast_in,
                                     uint8_T consume_bits,
                                     boolean_T consume_valid, boolean_T reset,
                                     uint32_T *msb_window_32,
                                     uint8_T *avail_out, boolean_T *tready_out,
                                     boolean_T *end_of_stream);
