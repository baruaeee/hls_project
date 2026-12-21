#include "axi_golomb_rice_unpack_fast_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_fast_fixpt_logger.h"
#include "axi_golomb_rice_unpack_fast_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    13, "axi_golomb_rice_unpack_fast_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V12/codegen/axi_golomb_rice_unpack_fast/"
    "fixpt/axi_golomb_rice_unpack_fast_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "axi_golomb_rice_unpack_fast_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void axi_golomb_rice_unpack_fast_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset, uint32_T *u_rec,
    boolean_T *u_valid, boolean_T *tready_out, boolean_T *saw_tlast)
{
  static uint64_T res_buf;
  static uint32_T d1_win;
  static uint16_T out_u;
  static uint8_T d1_avail;
  static uint8_T d1_k;
  static uint8_T d1_q;
  static uint8_T pending_consume;
  static uint8_T res_bits;
  static boolean_T d1_found;
  static boolean_T d1_valid;
  static boolean_T last_latched;
  static boolean_T out_vld;
  static boolean_T pending_cons_vld;
  emlrtStack b_st;
  emlrtStack st;
  uint64_T u;
  uint16_T next_u;
  uint16_T u_rec_out;
  uint8_T b_i1[8];
  uint8_T b_k_in;
  uint8_T i2_idx_0;
  uint8_T i2_idx_2;
  uint8_T i2_idx_3;
  uint8_T req_bits;
  boolean_T bits15[15];
  boolean_T v1[8];
  boolean_T can_push;
  boolean_T consumed_now;
  boolean_T d2_consumed;
  boolean_T next_cons_v;
  boolean_T next_vld;
  boolean_T pushed_now;
  boolean_T v2_idx_0;
  boolean_T v2_idx_1;
  boolean_T v2_idx_2;
  boolean_T v2_idx_3;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_k_in = static_cast<uint8_T>(k_in & 15);
  st.site = &emlrtRSI;
  if (!res_buf_not_empty || reset) {
    res_buf = 0UL;
    res_buf_not_empty = true;
    res_bits = 0U;
    last_latched = false;
    d1_win = 0U;
    d1_avail = 0U;
    d1_q = 0U;
    d1_found = false;
    d1_k = 0U;
    d1_valid = false;
    out_u = 0U;
    out_vld = false;
    pending_consume = 0U;
    pending_cons_vld = false;
  }
  consumed_now = false;
  if (pending_cons_vld && (pending_consume > 0) &&
      (pending_consume <= res_bits)) {
    res_buf <<= pending_consume;
    res_bits = static_cast<uint8_T>(
        static_cast<uint8_T>(res_bits - pending_consume) & 127);
    consumed_now = true;
  }
  if ((res_bits <= 32) && !last_latched) {
    can_push = true;
  } else {
    can_push = false;
  }
  *tready_out = can_push;
  pushed_now = false;
  if (tvalid_in && can_push) {
    res_buf |=
        static_cast<uint64_T>(tdata_in) << static_cast<uint8_T>(
            static_cast<uint8_T>(static_cast<uint16_T>(32U - res_bits) & 511) &
            63) &
        18014398509481983UL;
    res_bits = static_cast<uint8_T>(static_cast<uint8_T>(res_bits + 32) & 127);
    pushed_now = true;
    last_latched = (tlast_in || last_latched);
  }
  next_u = 0U;
  next_vld = false;
  pending_consume = 0U;
  next_cons_v = false;
  d2_consumed = false;
  if (d1_valid) {
    if (d1_found) {
      req_bits =
          static_cast<uint8_T>((static_cast<uint32_T>(d1_q) + d1_k) + 1U);
      if (d1_avail >= req_bits) {
        i2_idx_0 = 0U;
        if (d1_k > 0) {
          int32_T i1;
          int8_T i;
          if (static_cast<uint8_T>(static_cast<uint8_T>(32 - req_bits) & 32) !=
              0) {
            i = static_cast<int8_T>(
                -static_cast<int8_T>(static_cast<int8_T>(32 - req_bits) | -32));
          } else {
            i = static_cast<int8_T>(-static_cast<uint8_T>(
                static_cast<uint8_T>(32 - req_bits) & 31));
          }
          if (static_cast<uint8_T>(static_cast<uint8_T>(i) & 32) != 0) {
            i1 = i | -32;
          } else {
            i1 = static_cast<uint8_T>(static_cast<uint8_T>(i) & 31);
          }
          i2_idx_0 =
              static_cast<uint8_T>(d1_win >> static_cast<uint16_T>(-i1) &
                                   static_cast<uint8_T>((1U << d1_k) - 1U));
        }
        next_u = static_cast<uint16_T>(
            static_cast<uint16_T>(static_cast<uint32_T>(d1_q) << d1_k |
                                  i2_idx_0) &
            2047);
        next_vld = true;
        pending_consume = req_bits;
        next_cons_v = true;
        d2_consumed = true;
      }
    } else if ((d1_avail >= 27) && ((d1_win >> 16 & 1U) == 1U)) {
      next_u = static_cast<uint16_T>(d1_win >> 5 & 2047U);
      next_vld = true;
      pending_consume = 27U;
      next_cons_v = true;
      d2_consumed = true;
    }
  }
  u = res_buf >> 32;
  if (u > 4294967295UL) {
    u = 4294967295UL;
  }
  for (int32_T i_iter{0}; i_iter < 15; i_iter++) {
    bits15[i_iter] = ((static_cast<uint32_T>(u) &
                       1U << (31U - static_cast<uint32_T>(i_iter))) != 0U);
  }
  for (int32_T i_iter{0}; i_iter < 8; i_iter++) {
    v1[i_iter] = false;
    b_i1[i_iter] = 0U;
  }
  for (int32_T i_iter{0}; i_iter < 7; i_iter++) {
    i2_idx_0 = static_cast<uint8_T>(i_iter << 1);
    v2_idx_0 = bits15[i2_idx_0];
    if (v2_idx_0 || bits15[i2_idx_0 + 1]) {
      v2_idx_1 = true;
    } else {
      v2_idx_1 = false;
    }
    v1[i_iter] = v2_idx_1;
    if (v2_idx_0) {
      b_i1[i_iter] = i2_idx_0;
    } else {
      b_i1[i_iter] = static_cast<uint8_T>(i2_idx_0 + 1U);
    }
  }
  if (v1[0]) {
    v2_idx_0 = true;
    i2_idx_0 = b_i1[0];
  } else {
    v2_idx_0 = v1[1];
    i2_idx_0 = b_i1[1];
  }
  if (v1[2]) {
    v2_idx_1 = true;
    req_bits = b_i1[2];
  } else {
    v2_idx_1 = v1[3];
    req_bits = b_i1[3];
  }
  if (v1[4]) {
    v2_idx_2 = true;
    i2_idx_2 = b_i1[4];
  } else {
    v2_idx_2 = v1[5];
    i2_idx_2 = b_i1[5];
  }
  if (v1[6]) {
    v2_idx_3 = true;
    i2_idx_3 = b_i1[6];
  } else {
    v2_idx_3 = bits15[14];
    i2_idx_3 = 14U;
  }
  if (v2_idx_0) {
    v2_idx_1 = true;
    req_bits = i2_idx_0;
  }
  if (v2_idx_2) {
    v2_idx_3 = true;
    i2_idx_3 = i2_idx_2;
  }
  if (v2_idx_1) {
    v2_idx_2 = true;
  } else if (v2_idx_3) {
    v2_idx_2 = true;
    req_bits = i2_idx_3;
  } else {
    v2_idx_2 = false;
    req_bits = 15U;
  }
  if (!pending_cons_vld && !next_cons_v && (res_bits > 0) &&
      (d2_consumed || consumed_now || pushed_now || !d1_valid)) {
    v2_idx_0 = true;
  } else {
    v2_idx_0 = false;
  }
  u_rec_out = out_u;
  v2_idx_1 = out_vld;
  *saw_tlast = last_latched;
  if (v2_idx_0) {
    d1_win = static_cast<uint32_T>(u);
    d1_avail = res_bits;
    d1_q = req_bits;
    d1_found = v2_idx_2;
    d1_k = b_k_in;
    d1_valid = true;
  } else if (d2_consumed || consumed_now) {
    d1_valid = false;
  }
  out_u = next_u;
  out_vld = next_vld;
  pending_cons_vld = next_cons_v;
  b_st.site = &b_emlrtRSI;
  coder::f_axi_golomb_rice_unpack_fast_f(b_st, tdata_in, tvalid_in, tlast_in,
                                         b_k_in, reset, u_rec_out, v2_idx_1,
                                         can_push, last_latched);
  *u_rec = u_rec_out;
  *u_valid = v2_idx_1;
}
