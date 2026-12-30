#include "golomb_rice_decoder_signed_top_fixpt.h"
#include "golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

void c_axi_golomb_rice_unpack_bitser()
{
  bit_buf_not_empty = false;
}

void d_golomb_rice_decoder_signed_to()
{
  u_rec_q_not_empty = false;
}

void golomb_rice_decoder_top_init()
{
  u_hist_not_empty = false;
}
