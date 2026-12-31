#include "_coder_stage_b_predictor_qr_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced594f73d240145f28adad58c5834ef5848ea39e0a0e83c3155a6aab454b8b5ac771"
      "020d0ba4903f0d01a133ce38e3c59b1e3d7af4e8d18fe047f0e20c47"
      "3f8601b269f29ad7c456b0d2bc9965f3f2db7dbff776376f439604d6720142c8453294e8"
      "b5613d6fe811a30e12bb403c60d421a03399369079807f306a5e9634",
      "dad1868a5412a9d95390949656e82ab4a92b2a6dca8d362d0f908ad0a00541a45b56e571"
      "5f13572c90a9f4a1fef5528df2f5ad9648d45af3c0c3865531c7a388"
      "c41b2276813814381eb01de37b7f4c3e66ffa60b1fc39b5aa94ab91d4e516959e03559e5"
      "f654eeb55a5214aa7215a1a36876bf7e20bc97010fe40d189ee7969e",
      "6c0df519835f15a4ea81fd0e629fe904c167002fe467f8c2c1ad9f41a39db5303f7a088f"
      "d7f17f83f81101f8cbecab582e5d584f67a2cbaad0a6b1f83deec126"
      "979578b94cd5d83ec7cbe24eac9de01a258d4a7c974bc6a566ac0f56a914739abdd860d6"
      "1c21fbc42e8ac47d7d5ff2182f36eef36476507fbf9dac9331f23139",
      "2b7cd873e375bd5e41f822005fa93fcb6753c9d5dd14afe40bc9a7b9479bcd558b1f1b2e"
      "3c6e7e10441f97fd1ed27f529ffbb7278cf7ba4bbc0c7774eb0ced2f"
      "ecda2d4eafe3de42fc88007cbcebccdf57268defa4fbca55842f02f0065f6ee753f5dd8e"
      "b2965e7f91d9ef4a292dbe3c39fb4a11e97f5aff3fdc70e163389e06",
      "b8865cad5215f835a9f97d8ad8f3fb2f84c7ebf8bf43fc88007c64f9bda2ff88ca1169de"
      "98df41b61f5f7e5abee3e7fb51f28d2bdf3facef272a895ab626e733"
      "7bf97422c3b732f7fd7c7f48fc7c7f3af37d88f8f9be2f45242e3fdfff1f7c7ebeff3bf6"
      "95b073ff398ff6236167fb418013704ed39b73b6ebf59c065b2fec9c",
      "660ee04c6779998939ce883f7f9eefed76fae735cf8daf589c85af37ebcce736af302e6c"
      "5e3f058eee8fd94f058eb61f04ed42c6bd945eb6f5f2592f0b3a16b5"
      "94bb7a29495d730fc404ce3de36705eab0c07391299cca1617761d44ee4f21f761ee817c"
      "714be38b0067fa57a33e6e1e3defe097b5fd06c08388cede23ce1975",
      "99c8a44576488350bdc8a44a04c293927e6df7ffdb09fd0f031db6dff6e83fb3c3fca744"
      "d4bda77a1ce5c1ef22a9e8111c8ec4fcbe8c3c3f5ee3b8e51247143c"
      "67300ef69cc238c21e6bd8de4bfcce6d4675d70bb7fbf77eaff3819deb9bf30170381f4c"
      "ccfd02591f6ef91bda45f76597fe987db77d9fed8fa79dbf88d8bfe0",
      "c2ef36bed3c8fba43f9fa3e59f3de6fb08b3f705b11f04387ccffc88d8fd57ef994c7e03"
      "8425fb41",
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
          "Drive/01_GR_Encoder/z_comb/v3_latency_50ns/codegen/"
          "stage_b_predictor_qr/fixpt/stage_b_predictor_qr_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.6556481482));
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
      emlrtMxCreateString("/MATLAB "
                          "Drive/01_GR_Encoder/z_comb/v3_latency_50ns/codegen/"
                          "stage_b_predictor_qr/fixpt/fxptmp/"
                          "stage_b_predictor_qr_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.6570833334));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("BLMnN6V9bVzvgHfWzlkECG"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
