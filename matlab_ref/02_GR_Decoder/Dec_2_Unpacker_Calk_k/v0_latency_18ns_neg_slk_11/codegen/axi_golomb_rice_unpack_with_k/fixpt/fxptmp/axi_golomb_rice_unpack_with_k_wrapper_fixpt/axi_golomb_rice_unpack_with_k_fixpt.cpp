#include "axi_golomb_rice_unpack_with_k_fixpt.h"
#include "axi_golomb_rice_unpack_with_k_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

void c_axi_golomb_rice_unpack_bitser()
{
  bit_buf_not_empty = false;
}

void calc_rice_k_dec_init()
{
  u_hist_not_empty = false;
}

void d_axi_golomb_rice_unpack_with_k()
{
  k_reg_not_empty = false;
}
