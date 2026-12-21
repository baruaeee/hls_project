#include "axi_golomb_rice_unpack_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_fixpt_logger.h"
#include "axi_golomb_rice_unpack_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    13, "axi_golomb_rice_unpack_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v6/codegen/axi_golomb_rice_unpack/fixpt/"
    "axi_golomb_rice_unpack_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "axi_golomb_rice_unpack_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void axi_golomb_rice_unpack_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset, uint8_T *q_out,
    uint8_T *r_out, uint16_T *u_esc_out, boolean_T *is_escape_out,
    boolean_T *valid_out, boolean_T *last_out, boolean_T *tready_out)
{
  static uint32_T s1_hi;
  static uint32_T s1_lo;
  static const uint8_T uv[16]{4U, 3U, 2U, 2U, 1U, 1U, 1U, 1U,
                              0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U};
  static uint8_T p_q;
  static uint8_T s1_cnt;
  static const boolean_T bv[16]{false, true, true, true, true, true,
                                true,  true, true, true, true, true,
                                true,  true, true, true};
  static boolean_T p_active;
  static boolean_T p_has_stop;
  static boolean_T p_is_esc;
  static boolean_T s1_tlast;
  emlrtStack b_st;
  emlrtStack st;
  uint16_T var1;
  uint8_T b_k_in;
  uint8_T n2;
  uint8_T q_out_out;
  uint8_T r_out_out;
  boolean_T can_load;
  boolean_T fmo_13;
  boolean_T fmo_7;
  boolean_T fmo_8;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_k_in = static_cast<uint8_T>(k_in & 15);
  st.site = &emlrtRSI;
  if (!s1_init_not_empty || reset) {
    s1_hi = 0U;
    s1_lo = 0U;
    s1_cnt = 0U;
    s1_tlast = false;
    s1_init_not_empty = true;
    p_q = 0U;
    p_has_stop = false;
    p_is_esc = false;
    p_active = false;
  }
  can_load = (s1_cnt <= 32);
  *tready_out = can_load;
  q_out_out = 0U;
  r_out_out = 0U;
  var1 = 0U;
  fmo_7 = false;
  fmo_8 = false;
  if (p_active && p_has_stop) {
    if (p_is_esc) {
      if (s1_cnt >= 27) {
        var1 = static_cast<uint16_T>(s1_hi >> 5 & 1023U);
        q_out_out = 15U;
        fmo_7 = true;
        fmo_8 = true;
        s1_hi = s1_hi << 27 | s1_lo >> 5;
        s1_lo <<= 27;
        s1_cnt = static_cast<uint8_T>((s1_cnt - 27U) & 63U);
      }
    } else {
      n2 = static_cast<uint8_T>((static_cast<uint32_T>(p_q) + b_k_in) + 1U);
      if (s1_cnt >= n2) {
        if (b_k_in > 0) {
          r_out_out =
              static_cast<uint8_T>(s1_hi >> static_cast<uint16_T>(32U - n2) &
                                   static_cast<uint8_T>((1U << b_k_in) - 1U));
        }
        q_out_out = p_q;
        fmo_8 = true;
        s1_hi = s1_hi << static_cast<uint16_T>(static_cast<int8_T>(n2)) |
                s1_lo >> static_cast<uint16_T>(32U - n2);
        s1_lo <<= static_cast<uint16_T>(static_cast<int8_T>(n2));
        s1_cnt = static_cast<uint8_T>(static_cast<uint8_T>(s1_cnt - n2) & 63);
      }
    }
  }
  *is_escape_out = fmo_7;
  *valid_out = fmo_8;
  if (tvalid_in && can_load) {
    p_has_stop = true;
  } else {
    p_has_stop = false;
  }
  fmo_13 = false;
  if (p_has_stop) {
    if (s1_cnt == 0) {
      s1_hi = tdata_in;
      s1_lo = 0U;
    } else if (s1_cnt < 32) {
      s1_hi |= tdata_in >> s1_cnt;
      s1_lo = tdata_in << static_cast<int32_T>(32U - s1_cnt);
    } else {
      s1_lo = tdata_in;
    }
    s1_cnt = static_cast<uint8_T>(static_cast<uint8_T>(s1_cnt + 32) & 63);
    s1_tlast = (tlast_in || s1_tlast);
  }
  if (s1_tlast && !fmo_8 && (s1_cnt == 0)) {
    fmo_13 = true;
    s1_tlast = false;
  }
  *last_out = fmo_13;
  p_q = 0U;
  p_has_stop = false;
  p_is_esc = false;
  p_active = false;
  if (s1_cnt > 0) {
    int32_T i;
    uint16_T w16;
    uint8_T n0;
    w16 = static_cast<uint16_T>(s1_hi >> 16);
    n2 = static_cast<uint8_T>((static_cast<uint32_T>(w16 >> 8) & 15U) + 1U);
    p_q = static_cast<uint8_T>((static_cast<uint32_T>(w16 >> 4) & 15U) + 1U);
    n0 = static_cast<uint8_T>((w16 & 15U) + 1U);
    i = w16 >> 12;
    if (bv[i]) {
      p_q = uv[i];
      p_has_stop = true;
    } else if (bv[n2 - 1]) {
      p_q = static_cast<uint8_T>(uv[n2 - 1] + 4);
      p_has_stop = true;
    } else if (bv[p_q - 1]) {
      p_q = static_cast<uint8_T>(uv[p_q - 1] + 8);
      p_has_stop = true;
    } else if (bv[n0 - 1]) {
      p_q = static_cast<uint8_T>((uv[n0 - 1] + 12U) & 15U);
      p_has_stop = true;
    } else {
      p_q = 15U;
      p_has_stop = false;
    }
    if (p_has_stop && (s1_cnt > p_q)) {
      p_has_stop = true;
    } else {
      p_has_stop = false;
    }
    if (p_has_stop && (p_q >= 15)) {
      p_is_esc = true;
    }
    p_active = true;
  }
  b_st.site = &b_emlrtRSI;
  coder::f_axi_golomb_rice_unpack_fixpt_(b_st, tdata_in, tvalid_in, tlast_in,
                                         b_k_in, reset, q_out_out, r_out_out,
                                         var1, fmo_7, fmo_8, fmo_13, can_load);
  *q_out = q_out_out;
  *r_out = r_out_out;
  *u_esc_out = var1;
}
