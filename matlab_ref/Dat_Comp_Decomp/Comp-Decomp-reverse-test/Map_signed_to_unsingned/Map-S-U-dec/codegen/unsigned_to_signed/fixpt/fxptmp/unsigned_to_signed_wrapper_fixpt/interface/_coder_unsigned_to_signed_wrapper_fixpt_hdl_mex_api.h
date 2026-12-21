#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void d_unsigned_to_signed_fixpt_logg(const mxArray **plhs);

void d_unsigned_to_signed_wrapper_fi(const mxArray *const prhs[1],
                                     const mxArray **plhs);
