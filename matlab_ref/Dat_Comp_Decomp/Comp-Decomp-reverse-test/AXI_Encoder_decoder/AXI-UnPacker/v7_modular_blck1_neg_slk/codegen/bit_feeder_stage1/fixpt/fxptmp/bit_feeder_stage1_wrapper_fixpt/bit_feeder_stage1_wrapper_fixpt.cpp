#include "bit_feeder_stage1_wrapper_fixpt.h"
#include "bit_feeder_stage1_fixpt_logger.h"
#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    14, "bit_feeder_stage1_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/bit_feeder_stage1_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{5, "bit_feeder_stage1_fixpt_input_output_logger",
                              "src/LogInputsAndOutputs.cpp:55"};

void bit_feeder_stage1_wrapper_fixpt(const emlrtStack *sp, uint32_T tdata_in,
                                     boolean_T tvalid_in, boolean_T tlast_in,
                                     uint8_T consume_bits,
                                     boolean_T consume_valid, boolean_T reset,
                                     uint32_T *msb_window_32,
                                     uint8_T *avail_out, boolean_T *tready_out,
                                     boolean_T *end_of_stream)
{
  static uint64_T buf64;
  static uint8_T avail_u8;
  static boolean_T eof_latched;
  emlrtStack b_st;
  emlrtStack st;
  uint64_T u;
  uint32_T rem_no_acc_tmp;
  uint8_T b_consume_bits;
  uint8_T rem_no_acc;
  uint8_T shl_cons;
  boolean_T can_accept;
  boolean_T word_accepted;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_consume_bits = static_cast<uint8_T>(consume_bits & 31);
  st.site = &emlrtRSI;
  if (!buf64_not_empty || reset) {
    buf64 = 0UL;
    buf64_not_empty = true;
    avail_u8 = 0U;
    eof_latched = false;
  }
  if (!eof_latched && (avail_u8 <= 32)) {
    can_accept = true;
  } else {
    can_accept = false;
  }
  *tready_out = can_accept;
  if (tvalid_in && can_accept) {
    word_accepted = true;
  } else {
    word_accepted = false;
  }
  if (consume_valid && (b_consume_bits > 0)) {
    if (b_consume_bits > avail_u8) {
      shl_cons = static_cast<uint8_T>(avail_u8 & 31U);
    } else {
      shl_cons = b_consume_bits;
    }
  } else {
    shl_cons = 0U;
  }
  rem_no_acc_tmp = static_cast<uint32_T>(avail_u8) - shl_cons;
  rem_no_acc = static_cast<uint8_T>(static_cast<uint8_T>(rem_no_acc_tmp) & 127);
  if (shl_cons != 0) {
    buf64 <<= shl_cons;
  }
  if (word_accepted) {
    avail_u8 =
        static_cast<uint8_T>(static_cast<uint8_T>(rem_no_acc_tmp + 32U) & 127);
    buf64 |= static_cast<uint64_T>(tdata_in) << static_cast<uint8_T>(
                 static_cast<uint8_T>(static_cast<uint16_T>(32U - rem_no_acc) &
                                      511) &
                 63);
    eof_latched = (tlast_in || eof_latched);
  } else {
    avail_u8 = rem_no_acc;
  }
  u = buf64 >> 32;
  if (u > 4294967295UL) {
    u = 4294967295UL;
  }
  if (eof_latched && (avail_u8 == 0)) {
    word_accepted = true;
  } else {
    word_accepted = false;
  }
  *end_of_stream = word_accepted;
  b_st.site = &b_emlrtRSI;
  coder::b_bit_feeder_stage1_fixpt_logge(
      b_st, tdata_in, tvalid_in, tlast_in, b_consume_bits, consume_valid, reset,
      static_cast<uint32_T>(u), avail_u8, can_accept, word_accepted);
  *msb_window_32 = static_cast<uint32_T>(u);
  *avail_out = avail_u8;
}
