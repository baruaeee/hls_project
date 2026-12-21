#include "axi_golomb_rice_unpack_bitserial_fixpt_logger.h"
#include "axi_golomb_rice_unpack_bitserial_wrapper_fixpt_hdl_mex_data.h"
#include "axi_golomb_rice_unpack_bitserial_wrapper_fixpt_hdl_mex_types.h"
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

static coder::array<uint16_T, 2U> f_p;

static boolean_T f_p_not_empty;

static coder::array<boolean_T, 2U> g_p;

static boolean_T g_p_not_empty;

static coder::array<boolean_T, 2U> h_p;

static boolean_T h_p_not_empty;

static coder::array<boolean_T, 2U> i_p;

static boolean_T i_p_not_empty;

static emlrtRSInfo c_emlrtRSI{
    13, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo d_emlrtRSI{
    14, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo e_emlrtRSI{
    15, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo f_emlrtRSI{
    16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo g_emlrtRSI{
    17, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo h_emlrtRSI{
    18, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo i_emlrtRSI{
    19, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo j_emlrtRSI{
    20, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo k_emlrtRSI{
    21, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo l_emlrtRSI{
    32, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo m_emlrtRSI{
    33, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo n_emlrtRSI{
    34, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo o_emlrtRSI{
    35, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo p_emlrtRSI{
    36, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo q_emlrtRSI{
    37, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo r_emlrtRSI{
    38, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo s_emlrtRSI{
    39, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo t_emlrtRSI{
    40, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo u_emlrtRSI{
    87, "tdata_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo eb_emlrtRSI{
    134, "tvalid_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo fb_emlrtRSI{
    181, "tlast_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo gb_emlrtRSI{
    228, "k_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo hb_emlrtRSI{
    275, "reset_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo ib_emlrtRSI{
    322, "u_rec_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo jb_emlrtRSI{
    369, "u_valid_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo kb_emlrtRSI{
    416, "tready_out_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRSInfo lb_emlrtRSI{
    463, "saw_tlast_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtMCInfo b_emlrtMCI{
    25, 20, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtMCInfo c_emlrtMCI{
    25, 13, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo emlrtRTEI{
    31, 9, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo b_emlrtRTEI{
    82, 9, "tdata_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo f_emlrtRTEI{
    129, 9, "tvalid_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo g_emlrtRTEI{
    176, 9, "tlast_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo h_emlrtRTEI{
    223, 9, "k_in_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo i_emlrtRTEI{
    270, 9, "reset_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo j_emlrtRTEI{
    317, 9, "u_rec_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo k_emlrtRTEI{
    364, 9, "u_valid_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo l_emlrtRTEI{
    411, 9, "tready_out_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo m_emlrtRTEI{
    458, 9, "saw_tlast_TB_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static const int32_T iv[4]{0, 1, 2, 3};

static emlrtRSInfo mb_emlrtRSI{
    25, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo n_emlrtRTEI{
    44, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo o_emlrtRTEI{
    91, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo p_emlrtRTEI{
    138, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo q_emlrtRTEI{
    185, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo r_emlrtRTEI{
    232, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo s_emlrtRTEI{
    279, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo t_emlrtRTEI{
    326, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo u_emlrtRTEI{
    373, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static emlrtRTEInfo v_emlrtRTEI{
    420, 16, "axi_golomb_rice_unpack_bitserial_fixpt_logger",
    "/MATLAB "
    "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/AXI_Encoder_decoder/"
    "AXI-UnPacker/V13/codegen/axi_golomb_rice_unpack_bitse"
    "rial/fixpt/fxptmp/axi_golomb_rice_unpack_bitserial_fixpt_logger.m"};

static const mxArray *MException(const emlrtStack &sp, const mxArray *m,
                                 const mxArray *m1, emlrtMCInfo &location);

static void b_throw(const emlrtStack &sp, const mxArray *m,
                    emlrtMCInfo &location);

namespace coder {
static void b_reset_TB_logger(const emlrtStack &sp, array<boolean_T, 2U> &out);

static void b_saw_tlast_TB_logger(const emlrtStack &sp,
                                  array<boolean_T, 2U> &out);

static void b_tlast_in_TB_logger(const emlrtStack &sp,
                                 array<boolean_T, 2U> &out);

static void b_tready_out_TB_logger(const emlrtStack &sp,
                                   array<boolean_T, 2U> &out);

static void b_tvalid_in_TB_logger(const emlrtStack &sp,
                                  array<boolean_T, 2U> &out);

static void b_u_valid_TB_logger(const emlrtStack &sp,
                                array<boolean_T, 2U> &out);

static void k_in_TB_logger(const emlrtStack &sp, uint8_T v);

static void k_in_TB_logger(const emlrtStack &sp, array<uint8_T, 2U> &out);

static void reset_TB_logger(const emlrtStack &sp, boolean_T v);

static void saw_tlast_TB_logger(const emlrtStack &sp, boolean_T v);

static void tdata_in_TB_logger(const emlrtStack &sp, uint32_T v);

static void tdata_in_TB_logger(const emlrtStack &sp, array<uint32_T, 2U> &out);

static void tlast_in_TB_logger(const emlrtStack &sp, boolean_T v);

static void tready_out_TB_logger(const emlrtStack &sp, boolean_T v);

static void tvalid_in_TB_logger(const emlrtStack &sp, boolean_T v);

static void u_rec_TB_logger(const emlrtStack &sp, array<uint16_T, 2U> &out);

static void u_rec_TB_logger(const emlrtStack &sp, uint16_T v);

static void u_valid_TB_logger(const emlrtStack &sp, boolean_T v);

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
  if (!e_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &i_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = e_p.size(1);
  out.set_size(&r_emlrtRTEI, &sp, 1, e_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = e_p[i];
  }
  r.set_size(&r_emlrtRTEI, &sp, e_p.size(1));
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
  st.site = &hb_emlrtRSI;
  internal::nullAssignment(st, e_p, r);
  e_p_not_empty = (e_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_saw_tlast_TB_logger(const emlrtStack &sp,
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
  out.set_size(&v_emlrtRTEI, &sp, 1, i_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = i_p[i];
  }
  r.set_size(&v_emlrtRTEI, &sp, i_p.size(1));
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
  st.site = &lb_emlrtRSI;
  internal::nullAssignment(st, i_p, r);
  i_p_not_empty = (i_p.size(1) != 0);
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
    emlrtErrorWithMessageIdR2018a(&sp, &g_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = c_p.size(1);
  out.set_size(&p_emlrtRTEI, &sp, 1, c_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = c_p[i];
  }
  r.set_size(&p_emlrtRTEI, &sp, c_p.size(1));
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
  st.site = &fb_emlrtRSI;
  internal::nullAssignment(st, c_p, r);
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
  if (!h_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &l_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = h_p.size(1);
  out.set_size(&u_emlrtRTEI, &sp, 1, h_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = h_p[i];
  }
  r.set_size(&u_emlrtRTEI, &sp, h_p.size(1));
  scalarLB = (h_p.size(1) / 4) << 2;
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
  internal::nullAssignment(st, h_p, r);
  h_p_not_empty = (h_p.size(1) != 0);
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
    emlrtErrorWithMessageIdR2018a(&sp, &f_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = b_p.size(1);
  out.set_size(&o_emlrtRTEI, &sp, 1, b_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = b_p[i];
  }
  r.set_size(&o_emlrtRTEI, &sp, b_p.size(1));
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
  st.site = &eb_emlrtRSI;
  internal::nullAssignment(st, b_p, r);
  b_p_not_empty = (b_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void b_u_valid_TB_logger(const emlrtStack &sp, array<boolean_T, 2U> &out)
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
  out.set_size(&t_emlrtRTEI, &sp, 1, g_p.size(1));
  for (int32_T i{0}; i < loop_ub; i++) {
    out[i] = g_p[i];
  }
  r.set_size(&t_emlrtRTEI, &sp, g_p.size(1));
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
  st.site = &jb_emlrtRSI;
  internal::nullAssignment(st, g_p, r);
  g_p_not_empty = (g_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void k_in_TB_logger(const emlrtStack &sp, array<uint8_T, 2U> &out)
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
    emlrtErrorWithMessageIdR2018a(&sp, &h_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = d_p.size(1);
  out.set_size(&q_emlrtRTEI, &sp, 1, d_p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = d_p[k];
  }
  st.site = &gb_emlrtRSI;
  idx.set_size(&q_emlrtRTEI, &st, d_p.size(1));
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
  b_st.site = &v_emlrtRSI;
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
    emlrtErrorWithMessageIdR2018a(&b_st, &c_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &w_emlrtRSI;
  c_st.site = &x_emlrtRSI;
  b.set_size(&q_emlrtRTEI, &c_st, 1, d_p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &bb_emlrtRSI;
  if (d_p.size(1) > 2147483646) {
    e_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &y_emlrtRSI;
  nxout = 0;
  d_st.site = &db_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = d_p.size(1) - nxout;
  k0 = -1;
  c_st.site = &ab_emlrtRSI;
  if (d_p.size(1) > 2147483646) {
    d_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      d_p[k0] = d_p[k];
    }
  }
  if (nxout > d_p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &d_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  d_p.set_size(&q_emlrtRTEI, &b_st, d_p.size(0), nxout);
  d_p_not_empty = (d_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void k_in_TB_logger(const emlrtStack &sp, uint8_T v)
{
  if (!d_p_not_empty) {
    d_p.set_size(&q_emlrtRTEI, &sp, 1, 1);
    d_p[0] = v;
    d_p_not_empty = true;
  } else {
    int32_T i;
    i = d_p.size(1);
    d_p.set_size(&q_emlrtRTEI, &sp, d_p.size(0), d_p.size(1) + 1);
    d_p[i] = v;
  }
}

static void reset_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!e_p_not_empty) {
    e_p.set_size(&r_emlrtRTEI, &sp, 1, 1);
    e_p[0] = v;
    e_p_not_empty = true;
  } else {
    int32_T i;
    i = e_p.size(1);
    e_p.set_size(&r_emlrtRTEI, &sp, e_p.size(0), e_p.size(1) + 1);
    e_p[i] = v;
  }
}

static void saw_tlast_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!i_p_not_empty) {
    i_p.set_size(&v_emlrtRTEI, &sp, 1, 1);
    i_p[0] = v;
    i_p_not_empty = true;
  } else {
    int32_T i;
    i = i_p.size(1);
    i_p.set_size(&v_emlrtRTEI, &sp, i_p.size(0), i_p.size(1) + 1);
    i_p[i] = v;
  }
}

static void tdata_in_TB_logger(const emlrtStack &sp, array<uint32_T, 2U> &out)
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
  if (!p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &b_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = p.size(1);
  out.set_size(&n_emlrtRTEI, &sp, 1, p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = p[k];
  }
  st.site = &u_emlrtRSI;
  idx.set_size(&n_emlrtRTEI, &st, p.size(1));
  nxout = (p.size(1) / 4) << 2;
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
  b_st.site = &v_emlrtRSI;
  p_not_empty = true;
  nxout = 0;
  while (nxout <= p.size(1) - 1) {
    if (idx[nxout] > p.size(1)) {
      p_not_empty = false;
      break;
    } else {
      nxout++;
    }
  }
  if (!p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&b_st, &c_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &w_emlrtRSI;
  c_st.site = &x_emlrtRSI;
  b.set_size(&n_emlrtRTEI, &c_st, 1, p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &bb_emlrtRSI;
  if (p.size(1) > 2147483646) {
    e_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &y_emlrtRSI;
  nxout = 0;
  d_st.site = &db_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = p.size(1) - nxout;
  k0 = -1;
  c_st.site = &ab_emlrtRSI;
  if (p.size(1) > 2147483646) {
    d_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      p[k0] = p[k];
    }
  }
  if (nxout > p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &d_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  p.set_size(&n_emlrtRTEI, &b_st, p.size(0), nxout);
  p_not_empty = (p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void tdata_in_TB_logger(const emlrtStack &sp, uint32_T v)
{
  if (!p_not_empty) {
    p.set_size(&n_emlrtRTEI, &sp, 1, 1);
    p[0] = v;
    p_not_empty = true;
  } else {
    int32_T i;
    i = p.size(1);
    p.set_size(&n_emlrtRTEI, &sp, p.size(0), p.size(1) + 1);
    p[i] = v;
  }
}

static void tlast_in_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!c_p_not_empty) {
    c_p.set_size(&p_emlrtRTEI, &sp, 1, 1);
    c_p[0] = v;
    c_p_not_empty = true;
  } else {
    int32_T i;
    i = c_p.size(1);
    c_p.set_size(&p_emlrtRTEI, &sp, c_p.size(0), c_p.size(1) + 1);
    c_p[i] = v;
  }
}

static void tready_out_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!h_p_not_empty) {
    h_p.set_size(&u_emlrtRTEI, &sp, 1, 1);
    h_p[0] = v;
    h_p_not_empty = true;
  } else {
    int32_T i;
    i = h_p.size(1);
    h_p.set_size(&u_emlrtRTEI, &sp, h_p.size(0), h_p.size(1) + 1);
    h_p[i] = v;
  }
}

static void tvalid_in_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!b_p_not_empty) {
    b_p.set_size(&o_emlrtRTEI, &sp, 1, 1);
    b_p[0] = v;
    b_p_not_empty = true;
  } else {
    int32_T i;
    i = b_p.size(1);
    b_p.set_size(&o_emlrtRTEI, &sp, b_p.size(0), b_p.size(1) + 1);
    b_p[i] = v;
  }
}

static void u_rec_TB_logger(const emlrtStack &sp, uint16_T v)
{
  if (!f_p_not_empty) {
    f_p.set_size(&s_emlrtRTEI, &sp, 1, 1);
    f_p[0] = v;
    f_p_not_empty = true;
  } else {
    int32_T i;
    i = f_p.size(1);
    f_p.set_size(&s_emlrtRTEI, &sp, f_p.size(0), f_p.size(1) + 1);
    f_p[i] = v;
  }
}

static void u_rec_TB_logger(const emlrtStack &sp, array<uint16_T, 2U> &out)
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
  if (!f_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&sp, &j_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  loop_ub = f_p.size(1);
  out.set_size(&s_emlrtRTEI, &sp, 1, f_p.size(1));
  for (int32_T k{0}; k < loop_ub; k++) {
    out[k] = f_p[k];
  }
  st.site = &ib_emlrtRSI;
  idx.set_size(&s_emlrtRTEI, &st, f_p.size(1));
  nxout = (f_p.size(1) / 4) << 2;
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
  b_st.site = &v_emlrtRSI;
  f_p_not_empty = true;
  nxout = 0;
  while (nxout <= f_p.size(1) - 1) {
    if (idx[nxout] > f_p.size(1)) {
      f_p_not_empty = false;
      break;
    } else {
      nxout++;
    }
  }
  if (!f_p_not_empty) {
    emlrtErrorWithMessageIdR2018a(&b_st, &c_emlrtRTEI,
                                  "MATLAB:subsdeldimmismatch",
                                  "MATLAB:subsdeldimmismatch", 0);
  }
  b_st.site = &w_emlrtRSI;
  c_st.site = &x_emlrtRSI;
  b.set_size(&s_emlrtRTEI, &c_st, 1, f_p.size(1));
  if (loop_ub - 1 >= 0) {
    std::memset(&b[0], 0, static_cast<uint32_T>(loop_ub) * sizeof(boolean_T));
  }
  d_st.site = &bb_emlrtRSI;
  if (f_p.size(1) > 2147483646) {
    e_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    b[idx[k] - 1] = true;
  }
  c_st.site = &y_emlrtRSI;
  nxout = 0;
  d_st.site = &db_emlrtRSI;
  if (b.size(1) > 2147483646) {
    e_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &e_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    nxout += b[k];
  }
  nxout = f_p.size(1) - nxout;
  k0 = -1;
  c_st.site = &ab_emlrtRSI;
  if (f_p.size(1) > 2147483646) {
    d_st.site = &cb_emlrtRSI;
    emlrtErrorWithMessageIdR2018a(
        &d_st, &e_emlrtRTEI, "Coder:toolbox:int_forloop_overflow",
        "Coder:toolbox:int_forloop_overflow", 3, 4, 5, "int32");
  }
  for (int32_T k{0}; k < loop_ub; k++) {
    if ((k + 1 > b.size(1)) || !b[k]) {
      k0++;
      f_p[k0] = f_p[k];
    }
  }
  if (nxout > f_p.size(1)) {
    emlrtErrorWithMessageIdR2018a(&b_st, &d_emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  if (nxout < 1) {
    nxout = 0;
  }
  f_p.set_size(&s_emlrtRTEI, &b_st, f_p.size(0), nxout);
  f_p_not_empty = (f_p.size(1) != 0);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void u_valid_TB_logger(const emlrtStack &sp, boolean_T v)
{
  if (!g_p_not_empty) {
    g_p.set_size(&t_emlrtRTEI, &sp, 1, 1);
    g_p[0] = v;
    g_p_not_empty = true;
  } else {
    int32_T i;
    i = g_p.size(1);
    g_p.set_size(&t_emlrtRTEI, &sp, g_p.size(0), g_p.size(1) + 1);
    g_p[i] = v;
  }
}

void axi_golomb_rice_unpack_bitserial_fixpt_logger(const emlrtStack *sp,
                                                   struct0_T *loggedData)
{
  emlrtStack st;
  st.prev = sp;
  st.tls = sp->tls;
  if (!iterCount_not_empty) {
    emlrtErrorWithMessageIdR2018a(sp, &emlrtRTEI,
                                  "Coder:builtins:AssertionFailed",
                                  "Coder:builtins:AssertionFailed", 0);
  }
  st.site = &l_emlrtRSI;
  tdata_in_TB_logger(st, loggedData->inputs.tdata_in);
  st.site = &m_emlrtRSI;
  b_tvalid_in_TB_logger(st, loggedData->inputs.tvalid_in);
  st.site = &n_emlrtRSI;
  b_tlast_in_TB_logger(st, loggedData->inputs.tlast_in);
  st.site = &o_emlrtRSI;
  k_in_TB_logger(st, loggedData->inputs.k_in);
  st.site = &p_emlrtRSI;
  b_reset_TB_logger(st, loggedData->inputs.reset);
  st.site = &q_emlrtRSI;
  u_rec_TB_logger(st, loggedData->outputs.u_rec);
  st.site = &r_emlrtRSI;
  b_u_valid_TB_logger(st, loggedData->outputs.u_valid);
  st.site = &s_emlrtRSI;
  b_tready_out_TB_logger(st, loggedData->outputs.tready_out);
  st.site = &t_emlrtRSI;
  b_saw_tlast_TB_logger(st, loggedData->outputs.saw_tlast);
  loggedData->iterCount = iterCount;
}

void h_axi_golomb_rice_unpack_bitser(const emlrtStack &sp, uint32_T varargin_1,
                                     boolean_T varargin_2, boolean_T varargin_3,
                                     uint8_T varargin_4, boolean_T varargin_5,
                                     uint16_T varargin_6, boolean_T varargin_7,
                                     boolean_T varargin_8, boolean_T varargin_9)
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
  k_in_TB_logger(st, varargin_4);
  st.site = &g_emlrtRSI;
  reset_TB_logger(st, varargin_5);
  st.site = &h_emlrtRSI;
  u_rec_TB_logger(st, varargin_6);
  st.site = &i_emlrtRSI;
  u_valid_TB_logger(st, varargin_7);
  st.site = &j_emlrtRSI;
  tready_out_TB_logger(st, varargin_8);
  st.site = &k_emlrtRSI;
  saw_tlast_TB_logger(st, varargin_9);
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
    st.site = &mb_emlrtRSI;
    b_throw(st, MException(st, y, b_y, b_emlrtMCI), c_emlrtMCI);
  }
}

} // namespace coder
void e_axi_golomb_rice_unpack_bitser()
{
  iterCount = 0.0;
  iterCount_not_empty = true;
}

void k_in_TB_logger_emx_free()
{
}

void k_in_TB_logger_emx_init()
{
}

void k_in_TB_logger_init()
{
  d_p_not_empty = false;
}

void reset_TB_logger_emx_free()
{
}

void reset_TB_logger_emx_init()
{
}

void reset_TB_logger_init()
{
  e_p_not_empty = false;
}

void saw_tlast_TB_logger_emx_free()
{
}

void saw_tlast_TB_logger_emx_init()
{
}

void saw_tlast_TB_logger_init()
{
  i_p_not_empty = false;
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
  h_p_not_empty = false;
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

void u_rec_TB_logger_emx_free()
{
}

void u_rec_TB_logger_emx_init()
{
}

void u_rec_TB_logger_init()
{
  f_p_not_empty = false;
}

void u_valid_TB_logger_emx_free()
{
}

void u_valid_TB_logger_emx_init()
{
}

void u_valid_TB_logger_init()
{
  g_p_not_empty = false;
}
