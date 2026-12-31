#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void calc_rice_k_init();

void golomb_rice_encode_init();

int16_T neuron_predictor(int16_T x_in, boolean_T reset, int16_T &predicted);

void neuron_predictor_init();
