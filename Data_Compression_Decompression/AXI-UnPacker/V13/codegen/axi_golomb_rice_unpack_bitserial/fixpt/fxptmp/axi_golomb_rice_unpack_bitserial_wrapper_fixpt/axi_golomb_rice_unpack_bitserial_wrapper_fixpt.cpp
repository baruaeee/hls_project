#include "axi_golomb_rice_unpack_bitserial_wrapper_fixpt.h"
#include "axi_golomb_rice_unpack_bitserial_fixpt_logger.h"
#include "axi_golomb_rice_unpack_bitserial_wrapper_fixpt_hdl_mex_data.h"
#include "rt_nonfinite.h"

static emlrtRSInfo emlrtRSI{
    13, "axi_golomb_rice_unpack_bitserial_wrapper_fixpt",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/axi_golomb_rice_unpack_bitserial_wrapper_fixpt.m"};

static emlrtRSInfo b_emlrtRSI{
    5, "axi_golomb_rice_unpack_bitserial_fixpt_input_output_logger",
    "src/LogInputsAndOutputs.cpp:55"};

void axi_golomb_rice_unpack_bitserial_wrapper_fixpt(
    const emlrtStack *sp, uint32_T tdata_in, boolean_T tvalid_in,
    boolean_T tlast_in, uint8_T k_in, boolean_T reset, uint16_T *u_rec,
    boolean_T *u_valid, boolean_T *tready_out, boolean_T *saw_tlast)
{
  static uint64_T bit_buf;
  static uint16_T r_shift;
  static uint8_T avail_bits;
  static uint8_T bit_idx;
  static uint8_T k_latch;
  static uint8_T q_cnt;
  static uint8_T state;
  static boolean_T last_flag;
  emlrtStack b_st;
  emlrtStack st;
  uint16_T u_rec_out;
  uint8_T avail_n;
  uint8_T b_k_in;
  boolean_T can_accept;
  boolean_T vld_n;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  b_k_in = static_cast<uint8_T>(k_in & 15);
  st.site = &emlrtRSI;
  if (!bit_buf_not_empty || reset) {
    bit_buf = 0UL;
    bit_buf_not_empty = true;
    avail_bits = 0U;
    last_flag = false;
    state = 0U;
    q_cnt = 0U;
    r_shift = 0U;
    bit_idx = 0U;
    k_latch = 0U;
  }
  avail_n = avail_bits;
  u_rec_out = 0U;
  vld_n = false;
  if (avail_bits > 0) {
    uint8_T cur_bit;
    cur_bit = static_cast<uint8_T>(bit_buf >> 63 & 1UL);
    bit_buf <<= 1;
    avail_n = static_cast<uint8_T>((avail_bits - 1U) & 63U);
    if (state == 0) {
      if (cur_bit == 0) {
        q_cnt = static_cast<uint8_T>(static_cast<uint8_T>(q_cnt + 1) & 15);
      } else if (q_cnt >= 15) {
        state = 2U;
        bit_idx = 0U;
        r_shift = 0U;
      } else {
        k_latch = b_k_in;
        state = 1U;
        bit_idx = 0U;
        r_shift = 0U;
      }
    } else if (state == 1) {
      r_shift = static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(
              static_cast<uint16_T>(r_shift << 1) & 2047)) |
          cur_bit);
      if (bit_idx + 1U >= k_latch) {
        u_rec_out = static_cast<uint16_T>(
            static_cast<uint16_T>(static_cast<uint16_T>(q_cnt << k_latch) &
                                  2047) |
            r_shift);
        vld_n = true;
        q_cnt = 0U;
        state = 0U;
      } else {
        bit_idx = static_cast<uint8_T>(static_cast<uint8_T>(bit_idx + 1) & 15);
      }
    } else if (state == 2) {
      r_shift = static_cast<uint16_T>(
          static_cast<uint32_T>(static_cast<uint16_T>(
              static_cast<uint16_T>(r_shift << 1) & 2047)) |
          cur_bit);
      if (bit_idx + 1U >= 11U) {
        u_rec_out = r_shift;
        vld_n = true;
        q_cnt = 0U;
        state = 0U;
      } else {
        bit_idx = static_cast<uint8_T>(bit_idx + 1);
      }
    }
  }
  if ((avail_bits <= 32) && !last_flag) {
    can_accept = true;
  } else {
    can_accept = false;
  }
  *tready_out = can_accept;
  if (tvalid_in && can_accept) {
    bit_buf |=
        static_cast<uint64_T>(tdata_in) << static_cast<uint32_T>(
            static_cast<uint8_T>(static_cast<uint8_T>(32 - avail_n) & 63));
    avail_n = static_cast<uint8_T>(static_cast<uint8_T>(avail_n + 32) & 63);
    last_flag = (tlast_in || last_flag);
  }
  avail_bits = avail_n;
  *u_valid = vld_n;
  *saw_tlast = last_flag;
  b_st.site = &b_emlrtRSI;
  coder::h_axi_golomb_rice_unpack_bitser(b_st, tdata_in, tvalid_in, tlast_in,
                                         b_k_in, reset, u_rec_out, vld_n,
                                         can_accept, last_flag);
  *u_rec = u_rec_out;
}
