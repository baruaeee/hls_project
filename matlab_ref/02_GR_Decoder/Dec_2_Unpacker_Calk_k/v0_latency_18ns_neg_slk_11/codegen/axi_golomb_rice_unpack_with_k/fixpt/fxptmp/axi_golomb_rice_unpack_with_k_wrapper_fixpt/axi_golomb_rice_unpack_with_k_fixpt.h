#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_axi_golomb_rice_unpack_bitser();

void calc_rice_k_dec_init();

void d_axi_golomb_rice_unpack_with_k();
