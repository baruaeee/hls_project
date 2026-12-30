#include "golomb_rice_decoder_top_fixpt.h"
#include "golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

void c_axi_golomb_rice_unpack_bitser()
{
  bit_buf_not_empty = false;
}

void c_golomb_rice_decoder_top_fixpt()
{
  u_hist_not_empty = false;
}
