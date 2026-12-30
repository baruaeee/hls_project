#include "neuron_decompressor_fixpt.h"
#include "neuron_decompressor_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

void neuron_decompressor_fixpt_init()
{
  x_hist_not_empty = false;
}
