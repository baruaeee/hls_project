#include "golomb_rice_encoder_fixpt.h"
#include "golomb_rice_encoder_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static boolean_T x_hist_not_empty;

void calc_rice_k_init()
{
  initialized_not_empty = false;
}

void golomb_rice_encode_init()
{
  buf_hi_not_empty = false;
}

int16_T neuron_predictor(int16_T x_in, boolean_T reset, int16_T &predicted)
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
  static int16_T res_reg;
  static int16_T x_curr_for_mac;
  static int16_T x_for_mac_0;
  static int16_T x_for_mac_1;
  static int16_T x_for_mac_2;
  static int16_T x_for_mac_3;
  static int16_T x_for_prod_reg;
  static int16_T x_for_res_reg;
  static int8_T w_delta_reg[4];
  static boolean_T b_next_valid;
  static boolean_T delta_valid;
  static boolean_T mac_src_valid;
  static boolean_T prod_valid;
  static boolean_T res_valid;
  static boolean_T sum_valid;
  int32_T x;
  int16_T b_x;
  int16_T residual;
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
    x_curr_for_mac = 0;
    mac_src_valid = false;
    p1_reg = 0;
    p2_reg = 0;
    p3_reg = 0;
    p4_reg = 0;
    b_for_prod_reg = 0;
    x_for_prod_reg = 0;
    grad_x_prod_0 = 0;
    grad_x_prod_1 = 0;
    grad_x_prod_2 = 0;
    grad_x_prod_3 = 0;
    prod_valid = false;
    sum01_reg = 0;
    sum23_reg = 0;
    b_for_sum_reg = 0;
    x_for_res_reg = 0;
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
  residual = 0;
  if (b_next_valid) {
    b = b_next_reg;
  }
  if (delta_valid) {
    x = b + b_delta_reg;
    if (x > 32768) {
      x = 32768;
    }
    if (x < -32768) {
      b_next_reg = MIN_int16_T;
    } else {
      b_next_reg = static_cast<int16_T>(x);
    }
    b_next_valid = true;
    b_x = static_cast<int16_T>(w[0] + w_delta_reg[0]);
    if (b_x > 16384) {
      b_x = 16384;
    }
    if (b_x < -16384) {
      b_x = -16384;
    }
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_x) & 16384) != 0) {
      w[0] = static_cast<int16_T>(b_x | -16384);
    } else {
      w[0] = static_cast<int16_T>(static_cast<uint16_T>(b_x) & 16383);
    }
    b_x = static_cast<int16_T>(w[1] + w_delta_reg[1]);
    if (b_x > 16384) {
      b_x = 16384;
    }
    if (b_x < -16384) {
      b_x = -16384;
    }
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_x) & 16384) != 0) {
      w[1] = static_cast<int16_T>(b_x | -16384);
    } else {
      w[1] = static_cast<int16_T>(static_cast<uint16_T>(b_x) & 16383);
    }
    b_x = static_cast<int16_T>(w[2] + w_delta_reg[2]);
    if (b_x > 16384) {
      b_x = 16384;
    }
    if (b_x < -16384) {
      b_x = -16384;
    }
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_x) & 16384) != 0) {
      w[2] = static_cast<int16_T>(b_x | -16384);
    } else {
      w[2] = static_cast<int16_T>(static_cast<uint16_T>(b_x) & 16383);
    }
    b_x = static_cast<int16_T>(w[3] + w_delta_reg[3]);
    if (b_x > 16384) {
      b_x = 16384;
    }
    if (b_x < -16384) {
      b_x = -16384;
    }
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_x) & 16384) != 0) {
      w[3] = static_cast<int16_T>(b_x | -16384);
    } else {
      w[3] = static_cast<int16_T>(static_cast<uint16_T>(b_x) & 16383);
    }
  } else {
    b_next_reg = 0;
    b_next_valid = false;
  }
  if (res_valid) {
    b_delta_reg =
        static_cast<int16_T>(static_cast<int64_T>(res_reg << 12) >> 12);
    w_delta_reg[0] =
        static_cast<int8_T>(static_cast<int64_T>(res_reg * grad_x_res_0) >> 12);
    w_delta_reg[1] =
        static_cast<int8_T>(static_cast<int64_T>(res_reg * grad_x_res_1) >> 12);
    w_delta_reg[2] =
        static_cast<int8_T>(static_cast<int64_T>(res_reg * grad_x_res_2) >> 12);
    w_delta_reg[3] =
        static_cast<int8_T>(static_cast<int64_T>(res_reg * grad_x_res_3) >> 12);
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
    x = (b_for_sum_reg + sum01_reg) + sum23_reg;
    if ((static_cast<uint32_T>(x) & 4194304U) != 0U) {
      x |= -4194304;
    } else {
      x = static_cast<int32_T>(static_cast<uint32_T>(x) & 4194303U);
    }
    predicted = static_cast<int16_T>(static_cast<int64_T>(x) >> 12);
    b_x = static_cast<int16_T>(x_for_res_reg - predicted);
    if (static_cast<uint16_T>(static_cast<uint16_T>(b_x) & 1024) != 0) {
      residual = static_cast<int16_T>(b_x | -1024);
    } else {
      residual = static_cast<int16_T>(static_cast<uint16_T>(b_x) & 1023);
    }
    res_reg = residual;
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
    x = p1_reg + p2_reg;
    if ((static_cast<uint32_T>(x) & 8388608U) != 0U) {
      sum01_reg = x | -8388608;
    } else {
      sum01_reg = static_cast<int32_T>(static_cast<uint32_T>(x) & 8388607U);
    }
    x = p3_reg + p4_reg;
    if ((static_cast<uint32_T>(x) & 2097152U) != 0U) {
      sum23_reg = x | -2097152;
    } else {
      sum23_reg = static_cast<int32_T>(static_cast<uint32_T>(x) & 2097151U);
    }
    b_for_sum_reg = b_for_prod_reg;
    x_for_res_reg = x_for_prod_reg;
    grad_x_sum_0 = grad_x_prod_0;
    grad_x_sum_1 = grad_x_prod_1;
    grad_x_sum_2 = grad_x_prod_2;
    grad_x_sum_3 = grad_x_prod_3;
    sum_valid = true;
  } else {
    sum01_reg = 0;
    sum23_reg = 0;
    b_for_sum_reg = 0;
    x_for_res_reg = 0;
    grad_x_sum_0 = 0;
    grad_x_sum_1 = 0;
    grad_x_sum_2 = 0;
    grad_x_sum_3 = 0;
    sum_valid = false;
  }
  if (mac_src_valid) {
    x = x_for_mac_0 * w_upd_reg[0];
    if ((static_cast<uint32_T>(x) & 8388608U) != 0U) {
      p1_reg = x | -8388608;
    } else {
      p1_reg = static_cast<int32_T>(static_cast<uint32_T>(x) & 8388607U);
    }
    x = x_for_mac_1 * w_upd_reg[1];
    if ((static_cast<uint32_T>(x) & 262144U) != 0U) {
      p2_reg = x | -262144;
    } else {
      p2_reg = static_cast<int32_T>(static_cast<uint32_T>(x) & 262143U);
    }
    x = x_for_mac_2 * w_upd_reg[2];
    if ((static_cast<uint32_T>(x) & 1048576U) != 0U) {
      p3_reg = x | -1048576;
    } else {
      p3_reg = static_cast<int32_T>(static_cast<uint32_T>(x) & 1048575U);
    }
    x = x_for_mac_3 * w_upd_reg[3];
    if ((static_cast<uint32_T>(x) & 2097152U) != 0U) {
      p4_reg = x | -2097152;
    } else {
      p4_reg = static_cast<int32_T>(static_cast<uint32_T>(x) & 2097151U);
    }
    b_for_prod_reg = b_upd_reg;
    x_for_prod_reg = x_curr_for_mac;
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
  x_curr_for_mac = x_in;
  mac_src_valid = true;
  x_hist[3] = x_hist[2];
  x_hist[2] = x_hist[1];
  x_hist[1] = x_hist[0];
  x_hist[0] = x_in;
  return residual;
}

void neuron_predictor_init()
{
  x_hist_not_empty = false;
}
