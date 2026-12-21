#include "bit_feeder_stage1_fixpt_logger.h"
#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_data.h"
#include "bit_feeder_stage1_wrapper_fixpt_hdl_mex_types.h"
#include "nullAssignment.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cstring>
#include <emmintrin.h>

static real_T iterCount;

static boolean_T iterCount_not_empty;

static coder::array<uint32_T, 2U> p;

static boolean_T p_not_empty;

static coder::array<boolean_T, 2U> b_p;

static boolean_T b_p_not_empty;

static coder::array<boolean_T, 2U> c_p;

static boolean_T c_p_not_empty;

static coder::array<uint8_T, 2U> d_p;

static boolean_T d_p_not_empty;

static coder::array<boolean_T, 2U> e_p;

static boolean_T e_p_not_empty;

static coder::array<boolean_T, 2U> f_p;

static boolean_T f_p_not_empty;

static coder::array<uint32_T, 2U> g_p;

static boolean_T g_p_not_empty;

static coder::array<uint8_T, 2U> h_p;

static boolean_T h_p_not_empty;

static coder::array<boolean_T, 2U> i_p;

static boolean_T i_p_not_empty;

static coder::array<boolean_T, 2U> j_p;

static boolean_T j_p_not_empty;

static emlrtRSInfo c_emlrtRSI{
    13, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo d_emlrtRSI{
    14, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo e_emlrtRSI{
    15, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo f_emlrtRSI{
    16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo g_emlrtRSI{
    17, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo h_emlrtRSI{
    18, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo i_emlrtRSI{
    19, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo j_emlrtRSI{
    20, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo k_emlrtRSI{
    21, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo l_emlrtRSI{
    22, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo m_emlrtRSI{
    33, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo n_emlrtRSI{
    34, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo o_emlrtRSI{
    35, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo p_emlrtRSI{
    36, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo q_emlrtRSI{
    37, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo r_emlrtRSI{
    38, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo s_emlrtRSI{
    39, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo t_emlrtRSI{
    40, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo u_emlrtRSI{
    41, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo v_emlrtRSI{
    42, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo w_emlrtRSI{
    89, "tdata_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo gb_emlrtRSI{
    136, "tvalid_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo hb_emlrtRSI{
    183, "tlast_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo ib_emlrtRSI{
    230, "consume_bits_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo jb_emlrtRSI{
    277, "consume_valid_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo kb_emlrtRSI{
    324, "reset_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo lb_emlrtRSI{
    371, "msb_window_32_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo mb_emlrtRSI{
    418, "avail_out_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo nb_emlrtRSI{
    465, "tready_out_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRSInfo ob_emlrtRSI{
    512, "end_of_stream_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtMCInfo b_emlrtMCI{
    26, 20, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtMCInfo c_emlrtMCI{
    26, 13, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo emlrtRTEI{
    32, 9, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo b_emlrtRTEI{
    84, 9, "tdata_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo c_emlrtRTEI{
    131, 9, "tvalid_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo d_emlrtRTEI{
    178, 9, "tlast_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo e_emlrtRTEI{
    225, 9, "consume_bits_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo i_emlrtRTEI{
    272, 9, "consume_valid_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo j_emlrtRTEI{
    319, 9, "reset_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo k_emlrtRTEI{
    366, 9, "msb_window_32_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo l_emlrtRTEI{
    413, 9, "avail_out_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo m_emlrtRTEI{
    460, 9, "tready_out_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo n_emlrtRTEI{
    507, 9, "end_of_stream_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static const int32_T iv[4]{0, 1, 2, 3};

static emlrtRSInfo pb_emlrtRSI{
    26, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo o_emlrtRTEI{
    46, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo p_emlrtRTEI{
    93, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo q_emlrtRTEI{
    140, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo r_emlrtRTEI{
    187, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo s_emlrtRTEI{
    234, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo t_emlrtRTEI{
    281, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo u_emlrtRTEI{
    328, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo v_emlrtRTEI{
    375, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo w_emlrtRTEI{
    422, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static emlrtRTEInfo x_emlrtRTEI{
    469, 16, "bit_feeder_stage1_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/v7_modular/codegen/bit_feeder_stage1/fix"
    "pt/fxptmp/bit_feeder_stage1_fixpt_logger.m"};

static const mxArray *MException(const emlrtStack &sp, const mxArray *m,
                                 const mxArray *m1, emlrtMCInfo &location);

static void b_throw(const emlrtStack &sp, const mxArray *m,
                    emlrtMCInfo &location);

namespace coder {
static void avail_out_TB_logger(const emlrtStack &sp, uint8_T v);

static void avail_out_TB_logger(const emlrtStack &sp, array<uint8_T, 2U> &out);

static void b_consume_valid_TB_logger(const emlrtStack &sp,
                                      array<boolean_T, 2U> &out);

static void b_end_of_stream_TB_logger(const emlrtStack &sp,
                                      array<boolean_T, 2U> &out);

static void b_reset_TB_logger(const emlrtStack &sp, array<boolean_T, 2U> &out);

static void b_tlast_in_TB_logger(const emlrtStack &sp,
                                 array<boolean_T, 2U> &out);

static void b_tready_out_TB_logger(const emlrtStack &sp,
                                   array<boolean_T, 2U> &out);

static void b_tvalid_in_TB_logger(const emlrtStack &sp,
                                  array<boolean_T, 2U> &out);

static void consume_bits_TB_logger(const emlrtStack &sp, uint8_T v);

static void consume_bits_TB_logger(const emlrtStack &sp,
                                   array<uint8_T, 2U> &out);

static void consume_valid_TB_logger(const emlrtStack &sp, boolean_T v);

static void end_of_stream_TB_logger(const emlrtStack &sp, boolean_T v);

static void msb_window_32_TB_logger(const emlrtStack &sp, uint32_T v);

static void msb_window_32_TB_logger(const emlrtStack &sp,
                                    array<uint32_T, 2U> &out);

static void reset_TB_logger(const emlrtStack &sp, boolean_T v);

static void tdata_in_TB_logger(const emlrtStack &sp, uint32_T v);

static void tdata_in_TB_logger(const emlrtStack &sp, array<uint32_T, 2U> &out);

static void tlast_in_TB_logger(const emlrtStack &sp, boolean_T v);

static void tready_out_TB_logger(const emlrtStack &sp, boolean_T v);

static void tvalid_in_TB_logger(const emlrtStack &sp, boolean_T v);

} // namespace coder

static const mxArray *MException(const emlrtStack &sp, const mxArray *m,
                                 const mxArray *m1, emlrtMCInfo &location)
{
  const mxArray *pArrays[2];
  const mxArray *m2;
  pArrays[0] = m;
  pArrays[1] = m1;
  return emlrtCallMATLABR2012b((emlrtConstCTX)&sp, 1, &m2, 2, &pArrays[0],
                               "MException", true, &location);
}

static void b_throw(const emlrtStack &sp, const mxArray *m,
                    emlrtMCInfo &location)
{
  emlrtCallMATLABR2012b((emlrtConstCTX)&sp, 0, nullptr, 1, &m, "throw", true,
                        &location);
}

namespace coder {
static void avail_out_TB_logger(const emlrtStack &sp, array<uint8_T, 2U> &out)
{
  array<int32_T, 1U> idx;
  array<boolean_T, 2U> b;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack e_st;
  emlrtStack st;
  int32_T k0;
  int32_T loop_ub;
  int32_T nxout;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  e_st.prev = &d_st;
  e_st.tls = d_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!h_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &l_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = h_p.size(1);
  out.set_size(&v_emlrtRTEI, &sp, 1, h_p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = h_p[k];
  }
  st.site = &mb_emlrtRSI;
  idx.set_size(&v_emlrtRTEI, &st, h_p.size(1));
  nxout = (h_p.size(1) / 4) << 2;
  k0 = nxout - 4;
  for (int32_T k{0}; k <= k0; k += 4) {
    _mm_storeu_si128(
        (__m128i *)&idx[k],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(k),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T k{nxout}; k < loop_ub; k++) {
    idx[k] = k + 1;
  }
  b_st.site = &x_emlrtRSI;
  h_p_not_empty = true;
  nxout = 0;
  while (nxout <= h_p.size(1) - 1) {
    if (idx[nxout] > h_p.size(1)) {
      h_p_not_empty = false;
      break;
    } else {
      nxout++;
    }
  }
  if (!h_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&b_st, &f_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &y_emlrtRSI;
  c_st.site = &ab_emlrtRSI;
  b.set_size(&v_emlrtRTEI, &c_st, 1, h_p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &db_emlrtRSI;
  if (h_p.size(1) > 2147483646) {
    e_st.site = &eb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &h_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &bb_emlrtRSI;
  nxout = 0;
  d_st.site = &fb_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &eb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &h_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = h_p.size(1) - nxout;
  k0 = -1;
  c_st.site = &cb_emlrtRSI;
  if (h_p.size(1) > 2147483646) {
    d_st.site = &eb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &h_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      h_p[k0] = h_p[k];
    }
  }
  if (nxout > h_p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &g_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  h_p.set_size(&v_emlrtRTEI, &b_st, h_p.size(0), nxout);
  h_p_not_empty = (h_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void avail_out_TB_logger(const emlrtStack &sp, uint8_T v)
{
  if (!h_p_not_empty) {
    h_p.set_size(&v_emlrtRTEI, &sp, 1, 1);
    h_p[0] = v;
    h_p_not_empty = true;
  } else {
    int32_T i;
    i = h_p.size(1);
    h_p.set_size(&v_emlrtRTEI, &sp, h_p.size(0), h_p.size(1) + 1);
    h_p[i] = v;
  }
}

static void b_consume_valid_TB_logger(const emlrtStack &sp,
                                      array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!e_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &i_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = e_p.size(1);
  out.set_size(&s_emlrtRTEI, &sp, 1, e_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = e_p[i];
  }
  r.set_size(&s_emlrtRTEI, &sp, e_p.size(1));
  scalarLB = (e_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &jb_emlrtRSI;
  internal::b_nullAssignment(st, e_p, r);
  e_p_not_empty = (e_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_end_of_stream_TB_logger(const emlrtStack &sp,
                                      array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!j_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &n_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = j_p.size(1);
  out.set_size(&x_emlrtRTEI, &sp, 1, j_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = j_p[i];
  }
  r.set_size(&x_emlrtRTEI, &sp, j_p.size(1));
  scalarLB = (j_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &ob_emlrtRSI;
  internal::b_nullAssignment(st, j_p, r);
  j_p_not_empty = (j_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_reset_TB_logger(const emlrtStack &sp, array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!f_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &j_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = f_p.size(1);
  out.set_size(&t_emlrtRTEI, &sp, 1, f_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = f_p[i];
  }
  r.set_size(&t_emlrtRTEI, &sp, f_p.size(1));
  scalarLB = (f_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &kb_emlrtRSI;
  internal::b_nullAssignment(st, f_p, r);
  f_p_not_empty = (f_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_tlast_in_TB_logger(const emlrtStack &sp,
                                 array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!c_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &d_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = c_p.size(1);
  out.set_size(&q_emlrtRTEI, &sp, 1, c_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = c_p[i];
  }
  r.set_size(&q_emlrtRTEI, &sp, c_p.size(1));
  scalarLB = (c_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &hb_emlrtRSI;
  internal::b_nullAssignment(st, c_p, r);
  c_p_not_empty = (c_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_tready_out_TB_logger(const emlrtStack &sp,
                                   array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!i_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &m_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = i_p.size(1);
  out.set_size(&w_emlrtRTEI, &sp, 1, i_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = i_p[i];
  }
  r.set_size(&w_emlrtRTEI, &sp, i_p.size(1));
  scalarLB = (i_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &nb_emlrtRSI;
  internal::b_nullAssignment(st, i_p, r);
  i_p_not_empty = (i_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_tvalid_in_TB_logger(const emlrtStack &sp,
                                  array<boolean_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!b_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &c_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = b_p.size(1);
  out.set_size(&p_emlrtRTEI, &sp, 1, b_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = b_p[i];
  }
  r.set_size(&p_emlrtRTEI, &sp, b_p.size(1));
  scalarLB = (b_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &gb_emlrtRSI;
  internal::b_nullAssignment(st, b_p, r);
  b_p_not_empty = (b_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void consume_bits_TB_logger(const emlrtStack &sp, uint8_T v)
{
  if (!d_p_not_empty) {
    d_p.set_size(&r_emlrtRTEI, &sp, 1, 1);
    d_p[0] = v;
    d_p_not_empty = true;
  } else {
    int32_T i;
    i = d_p.size(1);
    d_p.set_size(&r_emlrtRTEI, &sp, d_p.size(0), d_p.size(1) + 1);
    d_p[i] = v;
  }
}

static void consume_bits_TB_logger(const emlrtStack &sp,
                                   array<uint8_T, 2U> &out)
{
  array<int32_T, 1U> idx;
  array<boolean_T, 2U> b;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack e_st;
  emlrtStack st;
  int32_T k0;
  int32_T loop_ub;
  int32_T nxout;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  e_st.prev = &d_st;
  e_st.tls = d_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!d_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &e_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = d_p.size(1);
  out.set_size(&r_emlrtRTEI, &sp, 1, d_p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = d_p[k];
  }
  st.site = &ib_emlrtRSI;
  idx.set_size(&r_emlrtRTEI, &st, d_p.size(1));
  nxout = (d_p.size(1) / 4) << 2;
  k0 = nxout - 4;
  for (int32_T k{0}; k <= k0; k += 4) {
    _mm_storeu_si128(
        (__m128i *)&idx[k],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(k),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T k{nxout}; k < loop_ub; k++) {
    idx[k] = k + 1;
  }
  b_st.site = &x_emlrtRSI;
  d_p_not_empty = true;
  nxout = 0;
  while (nxout <= d_p.size(1) - 1) {
    if (idx[nxout] > d_p.size(1)) {
      d_p_not_empty = false;
      break;
    } else {
      nxout++;
    }
  }
  if (!d_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&b_st, &f_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &y_emlrtRSI;
  c_st.site = &ab_emlrtRSI;
  b.set_size(&r_emlrtRTEI, &c_st, 1, d_p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &db_emlrtRSI;
  if (d_p.size(1) > 2147483646) {
    e_st.site = &eb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &h_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &bb_emlrtRSI;
  nxout = 0;
  d_st.site = &fb_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &eb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &h_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = d_p.size(1) - nxout;
  k0 = -1;
  c_st.site = &cb_emlrtRSI;
  if (d_p.size(1) > 2147483646) {
    d_st.site = &eb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &h_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      d_p[k0] = d_p[k];
    }
  }
  if (nxout > d_p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &g_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  d_p.set_size(&r_emlrtRTEI, &b_st, d_p.size(0), nxout);
  d_p_not_empty = (d_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void consume_valid_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!e_p_not_empty) {
    e_p.set_size(&s_emlrtRTEI, &sp, 1, 1);
    e_p[0] = v;
    e_p_not_empty = true;
  } else {
    int32_T i;
    i = e_p.size(1);
    e_p.set_size(&s_emlrtRTEI, &sp, e_p.size(0), e_p.size(1) + 1);
    e_p[i] = v;
  }
}

static void end_of_stream_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!j_p_not_empty) {
    j_p.set_size(&x_emlrtRTEI, &sp, 1, 1);
    j_p[0] = v;
    j_p_not_empty = true;
  } else {
    int32_T i;
    i = j_p.size(1);
    j_p.set_size(&x_emlrtRTEI, &sp, j_p.size(0), j_p.size(1) + 1);
    j_p[i] = v;
  }
}

static void msb_window_32_TB_logger(const emlrtStack &sp, uint32_T v)
{
  if (!g_p_not_empty) {
    g_p.set_size(&u_emlrtRTEI, &sp, 1, 1);
    g_p[0] = v;
    g_p_not_empty = true;
  } else {
    int32_T i;
    i = g_p.size(1);
    g_p.set_size(&u_emlrtRTEI, &sp, g_p.size(0), g_p.size(1) + 1);
    g_p[i] = v;
  }
}

static void msb_window_32_TB_logger(const emlrtStack &sp,
                                    array<uint32_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!g_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &k_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = g_p.size(1);
  out.set_size(&u_emlrtRTEI, &sp, 1, g_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = g_p[i];
  }
  r.set_size(&u_emlrtRTEI, &sp, g_p.size(1));
  scalarLB = (g_p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &lb_emlrtRSI;
  internal::nullAssignment(st, g_p, r);
  g_p_not_empty = (g_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void reset_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!f_p_not_empty) {
    f_p.set_size(&t_emlrtRTEI, &sp, 1, 1);
    f_p[0] = v;
    f_p_not_empty = true;
  } else {
    int32_T i;
    i = f_p.size(1);
    f_p.set_size(&t_emlrtRTEI, &sp, f_p.size(0), f_p.size(1) + 1);
    f_p[i] = v;
  }
}

static void tdata_in_TB_logger(const emlrtStack &sp, array<uint32_T, 2U> &out)
{
  array<int32_T, 1U> r;
  emlrtStack st;
  int32_T loop_ub;
  int32_T scalarLB;
  int32_T vectorUB;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (!p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &b_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = p.size(1);
  out.set_size(&o_emlrtRTEI, &sp, 1, p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = p[i];
  }
  r.set_size(&o_emlrtRTEI, &sp, p.size(1));
  scalarLB = (p.size(1) / 4) << 2;
  vectorUB = scalarLB - 4;
  for (int32_T i{0}; i <= vectorUB; i += 4) {
    _mm_storeu_si128(
        (__m128i *)&r[i],
        _mm_add_epi32(_mm_add_epi32(_mm_set1_epi32(i),
                                    _mm_loadu_si128((const __m128i *)&iv[0])),
                      _mm_set1_epi32(1)));
  }
  for (int32_T i{scalarLB}; i < loop_ub; i++) {
    r[i] = i + 1;
  }
  st.site = &w_emlrtRSI;
  internal::nullAssignment(st, p, r);
  p_not_empty = (p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void tdata_in_TB_logger(const emlrtStack &sp, uint32_T v)
{
  if (!p_not_empty) {
    p.set_size(&o_emlrtRTEI, &sp, 1, 1);
    p[0] = v;
    p_not_empty = true;
  } else {
    int32_T i;
    i = p.size(1);
    p.set_size(&o_emlrtRTEI, &sp, p.size(0), p.size(1) + 1);
    p[i] = v;
  }
}

static void tlast_in_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!c_p_not_empty) {
    c_p.set_size(&q_emlrtRTEI, &sp, 1, 1);
    c_p[0] = v;
    c_p_not_empty = true;
  } else {
    int32_T i;
    i = c_p.size(1);
    c_p.set_size(&q_emlrtRTEI, &sp, c_p.size(0), c_p.size(1) + 1);
    c_p[i] = v;
  }
}

static void tready_out_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!i_p_not_empty) {
    i_p.set_size(&w_emlrtRTEI, &sp, 1, 1);
    i_p[0] = v;
    i_p_not_empty = true;
  } else {
    int32_T i;
    i = i_p.size(1);
    i_p.set_size(&w_emlrtRTEI, &sp, i_p.size(0), i_p.size(1) + 1);
    i_p[i] = v;
  }
}

static void tvalid_in_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!b_p_not_empty) {
    b_p.set_size(&p_emlrtRTEI, &sp, 1, 1);
    b_p[0] = v;
    b_p_not_empty = true;
  } else {
    int32_T i;
    i = b_p.size(1);
    b_p.set_size(&p_emlrtRTEI, &sp, b_p.size(0), b_p.size(1) + 1);
    b_p[i] = v;
  }
}

} // namespace coder
void avail_out_TB_logger_emx_free()
{
}

void avail_out_TB_logger_emx_init()
{
}

void avail_out_TB_logger_init()
{
  h_p_not_empty = false;
}

void c_bit_feeder_stage1_fixpt_logge()
{
  iterCount = 0.0;
  iterCount_not_empty = true;
}

void c_consume_valid_TB_logger_emx_f()
{
}

void c_consume_valid_TB_logger_emx_i()
{
}

void c_end_of_stream_TB_logger_emx_f()
{
}

void c_end_of_stream_TB_logger_emx_i()
{
}

void c_msb_window_32_TB_logger_emx_f()
{
}

void c_msb_window_32_TB_logger_emx_i()
{
}

namespace coder {
void b_bit_feeder_stage1_fixpt_logge(const emlrtStack &sp, uint32_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     uint8_T varargin_4, boolean_T varargin_5,
                                     boolean_T varargin_6, uint32_T varargin_7,
                                     uint8_T varargin_8, boolean_T varargin_9,
                                     boolean_T varargin_10)
{
  static const int32_T b_iv[2]{1, 30};
  static const int32_T iv1[2]{1, 34};
  static const char_T b_u[34]{'R', 'e', 't', 'u', 'r', 'n', ' ', 'e', 'a',
                              'r', 'l', 'y', ' ', 'f', 'o', 'r', ' ', 'i',
                              'n', 'p', 'u', 't', ' ', 'c', 'o', 'm', 'p',
                              'u', 't', 'a', 't', 'i', 'o', 'n'};
  static const char_T u[30]{'C', 'o', 'd', 'e', 'r', ':', 'F', 'X', 'P', 'C',
                            'O', 'N', 'V', ':', 'M', 'A', 'T', 'L', 'A', 'B',
                            'S', 'i', 'm', 'B', 'a', 'i', 'l', 'O', 'u', 't'};
  emlrtStack st;
  const mxArray *b_y;
  const mxArray *m;
  const mxArray *y;
  st.prev = &sp;
  st.tls = sp.tls;
  st.site = &c_emlrtRSI;
  tdata_in_TB_logger(st, varargin_1);
  st.site = &d_emlrtRSI;
  tvalid_in_TB_logger(st, varargin_2);
  st.site = &e_emlrtRSI;
  tlast_in_TB_logger(st, varargin_3);
  st.site = &f_emlrtRSI;
  consume_bits_TB_logger(st, varargin_4);
  st.site = &g_emlrtRSI;
  consume_valid_TB_logger(st, varargin_5);
  st.site = &h_emlrtRSI;
  reset_TB_logger(st, varargin_6);
  st.site = &i_emlrtRSI;
  msb_window_32_TB_logger(st, varargin_7);
  st.site = &j_emlrtRSI;
  avail_out_TB_logger(st, varargin_8);
  st.site = &k_emlrtRSI;
  tready_out_TB_logger(st, varargin_9);
  st.site = &l_emlrtRSI;
  end_of_stream_TB_logger(st, varargin_10);
  iterCount++;
  if (iterCount >= rtInf) {
    y = nullptr;
    m = emlrtCreateCharArray(2, &b_iv[0]);
    emlrtInitCharArrayR2013a((emlrtConstCTX)&sp, 30, m, &u[0]);
    emlrtAssign(&y, m);
    b_y = nullptr;
    m = emlrtCreateCharArray(2, &iv1[0]);
    emlrtInitCharArrayR2013a((emlrtConstCTX)&sp, 34, m, &b_u[0]);
    emlrtAssign(&b_y, m);
    st.site = &pb_emlrtRSI;
    b_throw(st, MException(st, y, b_y, b_emlrtMCI), c_emlrtMCI);
  }
}

void bit_feeder_stage1_fixpt_logger(const emlrtStack *sp, struct0_T *loggedData)
{
  emlrtStack st;
  st.prev = sp;
  st.tls = sp->tls;
  if (!iterCount_not_empty) {
    emlrtErrorWithMessageIdR2018a(sp, &emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  st.site = &m_emlrtRSI;
  tdata_in_TB_logger(st, loggedData->inputs.tdata_in);
  st.site = &n_emlrtRSI;
  b_tvalid_in_TB_logger(st, loggedData->inputs.tvalid_in);
  st.site = &o_emlrtRSI;
  b_tlast_in_TB_logger(st, loggedData->inputs.tlast_in);
  st.site = &p_emlrtRSI;
  consume_bits_TB_logger(st, loggedData->inputs.consume_bits);
  st.site = &q_emlrtRSI;
  b_consume_valid_TB_logger(st, loggedData->inputs.consume_valid);
  st.site = &r_emlrtRSI;
  b_reset_TB_logger(st, loggedData->inputs.reset);
  st.site = &s_emlrtRSI;
  msb_window_32_TB_logger(st, loggedData->outputs.msb_window_32);
  st.site = &t_emlrtRSI;
  avail_out_TB_logger(st, loggedData->outputs.avail_out);
  st.site = &u_emlrtRSI;
  b_tready_out_TB_logger(st, loggedData->outputs.tready_out);
  st.site = &v_emlrtRSI;
  b_end_of_stream_TB_logger(st, loggedData->outputs.end_of_stream);
  loggedData->iterCount = iterCount;
}

} // namespace coder
void consume_bits_TB_logger_emx_free()
{
}

void consume_bits_TB_logger_emx_init()
{
}

void consume_bits_TB_logger_init()
{
  d_p_not_empty = false;
}

void consume_valid_TB_logger_init()
{
  e_p_not_empty = false;
}

void end_of_stream_TB_logger_init()
{
  j_p_not_empty = false;
}

void msb_window_32_TB_logger_init()
{
  g_p_not_empty = false;
}

void reset_TB_logger_emx_free()
{
}

void reset_TB_logger_emx_init()
{
}

void reset_TB_logger_init()
{
  f_p_not_empty = false;
}

void tdata_in_TB_logger_emx_free()
{
}

void tdata_in_TB_logger_emx_init()
{
}

void tdata_in_TB_logger_init()
{
  p_not_empty = false;
}

void tlast_in_TB_logger_emx_free()
{
}

void tlast_in_TB_logger_emx_init()
{
}

void tlast_in_TB_logger_init()
{
  c_p_not_empty = false;
}

void tready_out_TB_logger_emx_free()
{
}

void tready_out_TB_logger_emx_init()
{
}

void tready_out_TB_logger_init()
{
  i_p_not_empty = false;
}

void tvalid_in_TB_logger_emx_free()
{
}

void tvalid_in_TB_logger_emx_init()
{
}

void tvalid_in_TB_logger_init()
{
  b_p_not_empty = false;
}
