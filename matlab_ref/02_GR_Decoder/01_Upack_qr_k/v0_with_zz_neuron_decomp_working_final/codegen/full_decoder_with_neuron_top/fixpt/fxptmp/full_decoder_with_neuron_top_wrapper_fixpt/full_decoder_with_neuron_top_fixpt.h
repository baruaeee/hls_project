#pragma once

#include "rtwtypes.h"
#include "emlrt.h"
#include "mex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void c_axi_golomb_rice_unpack_bitser();

void c_golomb_rice_decoder_signed_to();

void d_full_decoder_with_neuron_top_();

void golomb_rice_decoder_top_init();

int16_T neuron_decompressor(int16_T residual_in, real_T predicted_in,
                            boolean_T reset, int16_T &predicted);

void neuron_decompressor_init();
