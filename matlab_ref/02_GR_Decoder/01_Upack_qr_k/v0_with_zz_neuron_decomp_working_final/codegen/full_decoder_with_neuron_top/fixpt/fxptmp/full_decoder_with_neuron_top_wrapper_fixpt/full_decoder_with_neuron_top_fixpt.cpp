#include "full_decoder_with_neuron_top_fixpt.h"
#include "full_decoder_with_neuron_top_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"
#include "mwmathutil.h"

static boolean_T x_hist_not_empty;

void c_axi_golomb_rice_unpack_bitser()
{
  bit_buf_not_empty = false;
}

void c_golomb_rice_decoder_signed_to()
{
  u_rec_q_not_empty = false;
}

void d_full_decoder_with_neuron_top_()
{
  e_q_not_empty = false;
}

void golomb_rice_decoder_top_init()
{
  u_hist_not_empty = false;
}

int16_T neuron_decompressor(int16_T residual_in, real_T predicted_in,
                            boolean_T reset, int16_T &predicted)
{
  static int32_T p1_reg;
  static int32_T p2_reg;
  static int32_T p3_reg;
  static int32_T p4_reg;
  static int32_T sum01_reg;
  static int32_T sum23_reg;
  static int16_T w[4];
  static int16_T w_upd_reg[4];
  static int16_T x_hist[4];
  static int16_T b;
  static int16_T b_delta_reg;
  static int16_T b_for_prod_reg;
  static int16_T b_for_sum_reg;
  static int16_T b_next_reg;
  static int16_T b_upd_reg;
  static int16_T grad_x_prod_0;
  static int16_T grad_x_prod_1;
  static int16_T grad_x_prod_2;
  static int16_T grad_x_prod_3;
  static int16_T grad_x_res_0;
  static int16_T grad_x_res_1;
  static int16_T grad_x_res_2;
  static int16_T grad_x_res_3;
  static int16_T grad_x_sum_0;
  static int16_T grad_x_sum_1;
  static int16_T grad_x_sum_2;
  static int16_T grad_x_sum_3;
  static int16_T res_for_prod_reg;
  static int16_T res_for_sum_reg;
  static int16_T res_reg;
  static int16_T x_for_mac_0;
  static int16_T x_for_mac_1;
  static int16_T x_for_mac_2;
  static int16_T x_for_mac_3;
  static int16_T x_for_prod_reg;
  static int16_T x_for_sum_reg;
  static int16_T x_rec_for_mac;
  static int8_T w_delta_reg[4];
  static boolean_T b_next_valid;
  static boolean_T delta_valid;
  static boolean_T mac_src_valid;
  static boolean_T prod_valid;
  static boolean_T res_valid;
  static boolean_T sum_valid;
  int32_T i1;
  int16_T i;
  int16_T res_val;
  int16_T x_curr;
  int16_T x_rec;
  if (static_cast<uint16_T>(static_cast<uint16_T>(residual_in) & 512) != 0) {
    res_val = static_cast<int16_T>(residual_in | -512);
  } else {
    res_val = static_cast<int16_T>(static_cast<uint16_T>(residual_in) & 511);
  }
  i = static_cast<int16_T>(muDoubleScalarRem(predicted_in, 2048.0));
  if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 1024) != 0) {
    i1 = i | -1024;
  } else {
    i1 = static_cast<uint16_T>(static_cast<uint16_T>(i) & 1023);
  }
  i = static_cast<int16_T>(i1 + res_val);
  if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 1024) != 0) {
    x_curr = static_cast<int16_T>(i | -1024);
  } else {
    x_curr = static_cast<int16_T>(static_cast<uint16_T>(i) & 1023);
  }
  if (!x_hist_not_empty || reset) {
    x_hist_not_empty = true;
    b = 0;
    b_next_reg = 0;
    b_next_valid = false;
    b_upd_reg = 0;
    x_for_mac_0 = 0;
    x_for_mac_1 = 0;
    x_for_mac_2 = 0;
    x_for_mac_3 = 0;
    x_rec_for_mac = 0;
    mac_src_valid = false;
    p1_reg = 0;
    p2_reg = 0;
    p3_reg = 0;
    p4_reg = 0;
    b_for_prod_reg = 0;
    x_for_prod_reg = 0;
    res_for_prod_reg = 0;
    grad_x_prod_0 = 0;
    grad_x_prod_1 = 0;
    grad_x_prod_2 = 0;
    grad_x_prod_3 = 0;
    prod_valid = false;
    sum01_reg = 0;
    sum23_reg = 0;
    b_for_sum_reg = 0;
    x_for_sum_reg = 0;
    res_for_sum_reg = 0;
    grad_x_sum_0 = 0;
    grad_x_sum_1 = 0;
    grad_x_sum_2 = 0;
    grad_x_sum_3 = 0;
    sum_valid = false;
    res_reg = 0;
    grad_x_res_0 = 0;
    grad_x_res_1 = 0;
    grad_x_res_2 = 0;
    grad_x_res_3 = 0;
    res_valid = false;
    x_hist[0] = 0;
    w_delta_reg[0] = 0;
    x_hist[1] = 0;
    w[1] = 0;
    w_upd_reg[1] = 0;
    w_delta_reg[1] = 0;
    x_hist[2] = 0;
    w[2] = 0;
    w_upd_reg[2] = 0;
    w_delta_reg[2] = 0;
    x_hist[3] = 0;
    w[3] = 0;
    w_upd_reg[3] = 0;
    w_delta_reg[3] = 0;
    w[0] = 4096;
    w_upd_reg[0] = 4096;
    b_delta_reg = 0;
    delta_valid = false;
  }
  predicted = 0;
  x_rec = 0;
  if (b_next_valid) {
    b = b_next_reg;
  }
  if (delta_valid) {
    i = static_cast<int16_T>(b + b_delta_reg);
    if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 2048) != 0) {
      b_next_reg = static_cast<int16_T>(i | -2048);
    } else {
      b_next_reg = static_cast<int16_T>(static_cast<uint16_T>(i) & 2047);
    }
    b_next_valid = true;
    i = static_cast<int16_T>(w[0] + w_delta_reg[0]);
    if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 8192) != 0) {
      w[0] = static_cast<int16_T>(i | -8192);
    } else {
      w[0] = static_cast<int16_T>(static_cast<uint16_T>(i) & 8191);
    }
    i = static_cast<int16_T>(w[1] + w_delta_reg[1]);
    if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 8192) != 0) {
      w[1] = static_cast<int16_T>(i | -8192);
    } else {
      w[1] = static_cast<int16_T>(static_cast<uint16_T>(i) & 8191);
    }
    i = static_cast<int16_T>(w[2] + w_delta_reg[2]);
    if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 8192) != 0) {
      w[2] = static_cast<int16_T>(i | -8192);
    } else {
      w[2] = static_cast<int16_T>(static_cast<uint16_T>(i) & 8191);
    }
    i = static_cast<int16_T>(w[3] + w_delta_reg[3]);
    if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 8192) != 0) {
      w[3] = static_cast<int16_T>(i | -8192);
    } else {
      w[3] = static_cast<int16_T>(static_cast<uint16_T>(i) & 8191);
    }
  } else {
    b_next_reg = 0;
    b_next_valid = false;
  }
  if (res_valid) {
    i = static_cast<int16_T>((static_cast<int64_T>(res_reg << 12) << 13) >> 25);
    if (static_cast<uint16_T>(static_cast<uint16_T>(i) & 512) != 0) {
      b_delta_reg = static_cast<int16_T>(i | -512);
    } else {
      b_delta_reg = static_cast<int16_T>(static_cast<uint16_T>(i) & 511);
    }
    w_delta_reg[0] = static_cast<int8_T>(
        (static_cast<int64_T>(res_reg * grad_x_res_0) << 13) >> 25);
    w_delta_reg[1] = static_cast<int8_T>(
        (static_cast<int64_T>(res_reg * grad_x_res_1) << 13) >> 25);
    w_delta_reg[2] = static_cast<int8_T>(
        (static_cast<int64_T>(res_reg * grad_x_res_2) << 13) >> 25);
    w_delta_reg[3] = static_cast<int8_T>(
        (static_cast<int64_T>(res_reg * grad_x_res_3) << 13) >> 25);
    delta_valid = true;
  } else {
    b_delta_reg = 0;
    w_delta_reg[0] = 0;
    w_delta_reg[1] = 0;
    w_delta_reg[2] = 0;
    w_delta_reg[3] = 0;
    delta_valid = false;
  }
  if (sum_valid) {
    i1 = (b_for_sum_reg + sum01_reg) + sum23_reg;
    if ((static_cast<uint32_T>(i1) & 4194304U) != 0U) {
      i1 |= -4194304;
    } else {
      i1 = static_cast<int32_T>(static_cast<uint32_T>(i1) & 4194303U);
    }
    predicted = static_cast<int16_T>((static_cast<int64_T>(i1) << 13) >> 25);
    x_rec = x_for_sum_reg;
    res_reg = res_for_sum_reg;
    grad_x_res_0 = grad_x_sum_0;
    grad_x_res_1 = grad_x_sum_1;
    grad_x_res_2 = grad_x_sum_2;
    grad_x_res_3 = grad_x_sum_3;
    res_valid = true;
  } else {
    res_reg = 0;
    grad_x_res_0 = 0;
    grad_x_res_1 = 0;
    grad_x_res_2 = 0;
    grad_x_res_3 = 0;
    res_valid = false;
  }
  if (prod_valid) {
    i1 = p1_reg + p2_reg;
    if ((static_cast<uint32_T>(i1) & 4194304U) != 0U) {
      sum01_reg = i1 | -4194304;
    } else {
      sum01_reg = static_cast<int32_T>(static_cast<uint32_T>(i1) & 4194303U);
    }
    sum23_reg = p3_reg + p4_reg;
    b_for_sum_reg = b_for_prod_reg;
    x_for_sum_reg = x_for_prod_reg;
    res_for_sum_reg = res_for_prod_reg;
    grad_x_sum_0 = grad_x_prod_0;
    grad_x_sum_1 = grad_x_prod_1;
    grad_x_sum_2 = grad_x_prod_2;
    grad_x_sum_3 = grad_x_prod_3;
    sum_valid = true;
  } else {
    sum01_reg = 0;
    sum23_reg = 0;
    b_for_sum_reg = 0;
    x_for_sum_reg = 0;
    res_for_sum_reg = 0;
    grad_x_sum_0 = 0;
    grad_x_sum_1 = 0;
    grad_x_sum_2 = 0;
    grad_x_sum_3 = 0;
    sum_valid = false;
  }
  if (mac_src_valid) {
    i1 = x_for_mac_0 * w_upd_reg[0];
    if ((static_cast<uint32_T>(i1) & 8388608U) != 0U) {
      p1_reg = i1 | -8388608;
    } else {
      p1_reg = static_cast<int32_T>(static_cast<uint32_T>(i1) & 8388607U);
    }
    i1 = x_for_mac_1 * w_upd_reg[1];
    if ((static_cast<uint32_T>(i1) & 1048576U) != 0U) {
      p2_reg = i1 | -1048576;
    } else {
      p2_reg = static_cast<int32_T>(static_cast<uint32_T>(i1) & 1048575U);
    }
    i1 = x_for_mac_2 * w_upd_reg[2];
    if ((static_cast<uint32_T>(i1) & 2097152U) != 0U) {
      p3_reg = i1 | -2097152;
    } else {
      p3_reg = static_cast<int32_T>(static_cast<uint32_T>(i1) & 2097151U);
    }
    i1 = x_for_mac_3 * w_upd_reg[3];
    if ((static_cast<uint32_T>(i1) & 2097152U) != 0U) {
      p4_reg = i1 | -2097152;
    } else {
      p4_reg = static_cast<int32_T>(static_cast<uint32_T>(i1) & 2097151U);
    }
    b_for_prod_reg = b_upd_reg;
    x_for_prod_reg = x_rec_for_mac;
    res_for_prod_reg = res_val;
    grad_x_prod_0 = x_for_mac_0;
    grad_x_prod_1 = x_for_mac_1;
    grad_x_prod_2 = x_for_mac_2;
    grad_x_prod_3 = x_for_mac_3;
    prod_valid = true;
  } else {
    p1_reg = 0;
    p2_reg = 0;
    p3_reg = 0;
    p4_reg = 0;
    b_for_prod_reg = 0;
    x_for_prod_reg = 0;
    res_for_prod_reg = 0;
    grad_x_prod_0 = 0;
    grad_x_prod_1 = 0;
    grad_x_prod_2 = 0;
    grad_x_prod_3 = 0;
    prod_valid = false;
  }
  w_upd_reg[0] = w[0];
  w_upd_reg[1] = w[1];
  w_upd_reg[2] = w[2];
  w_upd_reg[3] = w[3];
  b_upd_reg = b;
  x_for_mac_0 = x_hist[0];
  x_for_mac_1 = x_hist[1];
  x_for_mac_2 = x_hist[2];
  x_for_mac_3 = x_hist[3];
  x_rec_for_mac = x_curr;
  mac_src_valid = true;
  x_hist[3] = x_hist[2];
  x_hist[2] = x_hist[1];
  x_hist[1] = x_hist[0];
  x_hist[0] = x_curr;
  return x_rec;
}

void neuron_decompressor_init()
{
  x_hist_not_empty = false;
}
