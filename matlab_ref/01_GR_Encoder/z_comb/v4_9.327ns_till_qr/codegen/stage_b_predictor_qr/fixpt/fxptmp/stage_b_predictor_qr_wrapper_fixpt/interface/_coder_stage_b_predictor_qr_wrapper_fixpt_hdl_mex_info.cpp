#include "_coder_stage_b_predictor_qr_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59cd53d34014df96826005eb41073d55c7713cb56540068fd8523fb0821405c671"
      "d2926e436cbe4cd316bce845c79b1e9dd183478f1efd53bc38d3a37f"
      "86699b0dc9338f84af8a253bb3ddbcfc76dfefbd7dc9db6d9644ee1722849009d22bc9cb"
      "bd76dc9213561b25ee02f188d5c680cccab0858c03fc83d5f2aa62d0",
      "6da327286599da2345456b18ab3b1aad9b824eebaad4a4952e521525ba2acab4e8141e75"
      "2439ef806ca10375aeb35b94af151b32d1b7eabb164a4ec19e8f12e2"
      "6f8cb80bc46181f301fb31bef707e463faaff9f031bc6e9405ca6d729a4e2b226fa83af7"
      "52e75a7a59d3a8ce55c56dcd70dbf513e1bd0078206fc4b2bc905d2a",
      "f6e4118b5f17156157ff36a29fc904c147002fe467f8e4eead5f51ab9fb3323bda084fd0"
      "f97f8dd89100f8b385e7e9c2fceac3f93bc99c2e36693a33c5dd5de1"
      "16145ead503dfd8ae3557933dd9ce16ea76666943a678892648628dd8105aaa4bde297ee"
      "c6cd1372873625fb3edfe703fa8bcdfb3819edb6ef3edfaa75da7ef1",
      "b1725af8b0f726e8f37a11e14b00bcb6b65ca83c2818d5d6d493954c2b5f90d4bcecb063"
      "d987c7cf0e82c8fdd2df46c60fea7bffe690fe5ef1f197e19e469da2"
      "f5855dfbf91974de5b881d0980f7fb390bd795c1e23becba7209e14b007c6941a9df6bc9"
      "8bd9a5c6da2cdfcce536a61ebfc80dceba5242c69fd4ff0f577df818",
      "8e27014e520581eac0ae41cdef43c49ddf7f233c41e7ff2d624702e0c798dfabe68faced"
      "91e6ad08a79cfbbf12e2d751e5a71b5fc27c7f9c7cfdcaf7da536576"
      "23232cd6a6cb7cbe90cb15b3f3d33bf930dfc312e6fb9399ef6324ccf79d5242fc0af3fd"
      "ffc117e6fba3d1afc5bdc78f05d49f887beb8f029c80739af698b7de",
      "a0e734d8f3c2ce69c600ce64969759b1e719b167fff9deada7735eb3667dc3e21c7ced51"
      "6f3ebfb842bfb0b87e8aec3d1ed33f17d95b7f14f48b59f7e6ccba6e"
      "d6af669d34b1a4a3de346b59d9b1d740acc0d8337e56a10c2b3c1719c2a95c7e61d751e4"
      "fe10721fe61ec89771749e003893bf5bed41f3e8590fbb9cfd97011e",
      "4564b68f3863b515a29206d92412a16655894044c293b279edb6ffc721ed8f0319f65f0f"
      "683fd3c3eca74436ada7a61f95ee6f8a544d0ffef6c4febe8cbc3f41"
      "fdb8eee34712bc67d00ff69e423fe2fb6cf7e3bf779ffede8511f1fbde1f341ed8b9be1d"
      "0f80c378b062af17c8f3e197bfa15e745df6198fe9f75bf7d9fa78d2",
      "f94b88fe733efc7ef33b8cec27c3781e2fffe801f7234cdf37447f14e0709ff911d1fbaf"
      "f699acfc018246fe76",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9400U, &nameCaptureInfo);
  return nameCaptureInfo;
}

mxArray *emlrtMexFcnProperties()
{
  mxArray *xEntryPoints;
  mxArray *xInputs;
  mxArray *xResult;
  const char_T *epFieldName[7]{
      "QualifiedName",    "NumberOfInputs", "NumberOfOutputs", "ConstantInputs",
      "ResolvedFilePath", "TimeStamp",      "Visible"};
  const char_T *propFieldName[7]{
      "Version",      "ResolvedFunctions", "Checksum", "EntryPoints",
      "CoverageInfo", "IsPolymorphic",     "AuxData"};
  uint8_T v[216]{
      0U,   1U,   73U,  77U,  0U,   0U,   0U,   0U,   14U,  0U,   0U,   0U,
      200U, 0U,   0U,   0U,   6U,   0U,   0U,   0U,   8U,   0U,   0U,   0U,
      2U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,   5U,   0U,   0U,   0U,
      8U,   0U,   0U,   0U,   1U,   0U,   0U,   0U,   1U,   0U,   0U,   0U,
      1U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,   5U,   0U,   4U,   0U,
      17U,  0U,   0U,   0U,   1U,   0U,   0U,   0U,   17U,  0U,   0U,   0U,
      67U,  108U, 97U,  115U, 115U, 69U,  110U, 116U, 114U, 121U, 80U,  111U,
      105U, 110U, 116U, 115U, 0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
      14U,  0U,   0U,   0U,   112U, 0U,   0U,   0U,   6U,   0U,   0U,   0U,
      8U,   0U,   0U,   0U,   2U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
      5U,   0U,   0U,   0U,   8U,   0U,   0U,   0U,   1U,   0U,   0U,   0U,
      0U,   0U,   0U,   0U,   1U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
      5U,   0U,   4U,   0U,   14U,  0U,   0U,   0U,   1U,   0U,   0U,   0U,
      56U,  0U,   0U,   0U,   81U,  117U, 97U,  108U, 105U, 102U, 105U, 101U,
      100U, 78U,  97U,  109U, 101U, 0U,   77U,  101U, 116U, 104U, 111U, 100U,
      115U, 0U,   0U,   0U,   0U,   0U,   0U,   0U,   80U,  114U, 111U, 112U,
      101U, 114U, 116U, 105U, 101U, 115U, 0U,   0U,   0U,   0U,   72U,  97U,
      110U, 100U, 108U, 101U, 0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U};
  xEntryPoints =
      emlrtCreateStructMatrix(1, 2, 7, (const char_T **)&epFieldName[0]);
  xInputs = emlrtCreateLogicalMatrix(1, 2);
  emlrtSetField(xEntryPoints, 0, "QualifiedName",
                emlrtMxCreateString("stage_b_predictor_qr_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(7.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/01_GR_Encoder/z_comb/v4_9.44ns_till_qr/codegen/"
          "stage_b_predictor_qr/fixpt/stage_b_predictor_qr_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740347.0015509259));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("stage_b_predictor_qr_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/01_GR_Encoder/z_comb/v4_9.44ns_till_qr/codegen/"
          "stage_b_predictor_qr/fixpt/fxptmp/stage_b_predictor_qr_fixpt_logger"
          ".m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740347.0034027778));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("zHzCVnsRayh0DUkz7LkRwB"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
