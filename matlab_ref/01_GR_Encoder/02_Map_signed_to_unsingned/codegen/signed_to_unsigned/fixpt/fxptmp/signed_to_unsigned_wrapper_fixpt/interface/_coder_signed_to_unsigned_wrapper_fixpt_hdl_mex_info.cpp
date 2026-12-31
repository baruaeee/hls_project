#include "_coder_signed_to_unsigned_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[8]{
      "789ced59cd4edb4010de9800e1af4d2f889e9a634f24a050d25b034d21a2299444fca8aa"
      "9c946c824becb84e02a45225a43e407bec91631fa38fd14b258e3df2"
      "08b5935dc79e7a580325e5c7236dd6e36f77bed99dcdec264b42d95c8810728f3079d8ad"
      "26981a65b544dc02f110abc340e732c89009807f61f54e5d6bd2c366",
      "57d14a2ab57b2a9ade6a16da3a6d988a411bf5da3e2d77908a52a30545a579a7f2cad2d4"
      "170ec8562cc87a5edca53b7bf9964a8cdd46cfc39a53b1e7a3888c37"
      "4cdc027128703e603bce7774413e6e3f26e0e37843a96ab42c37eb724b63cf074649d7a9"
      "21579443bdc9fdf989f03d00f6215f88799c5b5ccd77f5a12e6fd350",
      "b46a6fbc87887dae13041f02bc909fe353bd57bf24d6ce59b81f27088fdf79ff84f81105"
      "f89bccdb782e5d78995e883d37947d1a4fccc84beb7246dba997a911"
      "4fcccab9922ebba3a3594adc6a50a55afcefc8c53b11f300dc219d5689785ddff7395e6c"
      "de2748a4534fcac93dd2473e2e77850ffbdef85daf93085f14e0cb89",
      "edcc5672363d93dfa5d983bdb98ca23668a6e7c79a8047e40741f47ed93f41fadfd6effd"
      "65d7cd14d0e17839eee1d49dd857f8b3689c7ee7bb85f81105787fd7"
      "57b09fdc36be7eed27d97632955eddfca0ef6fbc563fb617de6b6abbb1787bf69322d2ff"
      "bafe5e7824e0e3389604e45abd5aa58630dfddf4bc3e40dc79fd37c2",
      "e377de3f237e44017e8579bd627ea83a9ade59643b59be7f79a914e4f92be5eb5b9edf5e"
      "aaae3d9d4bcc173692adf927ebd99595e5f58520cf4309f2fcf5caf3"
      "6112e4794b8ac8b8823c7f33f8823cff6fec1f8d7af71ff1693f36ea6d5f023801f730a7"
      "116fbb7eef61b0f5c2ef614600ce759e97b9d8eb17f1e7fcf9de6dc7",
      "ba8fd964ff56c90ebed3616f3e515ce1b8b0b87e0b9ddd1fb39f0a9d6d5f02edc2ec5dca"
      "2c5b663936cb9489c51ce5b1594a5adbde033181b1e7fcbc401d1678"
      "ff318053b9c6853d4bc8fb01e43dcc3d902fe1687c0fe076dc587dd13c3aece197b37d0a"
      "e012d079cdcf116552272df28ed40875f9797c493f234087ed9ff9f4",
      "738cd594a8a697d4f4b7dcf99c2615a238fcfd71497fc705fe1605fe727d0cd4de7e63a3"
      "119f97fd8e07bbc7e6ed6382f170b1f72924df88f2191657685f17f4"
      "c7ec8bf641be5f5c77fe22627f9cb8e5bcf33b889caf82785e2d7fe482fb33b7f71db12f"
      "011c9ebbbe2276ffd7b98bcb1fb944d7b3",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9128U, &nameCaptureInfo);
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
  xInputs = emlrtCreateLogicalMatrix(1, 1);
  emlrtSetField(xEntryPoints, 0, "QualifiedName",
                emlrtMxCreateString("signed_to_unsigned_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/01_GR_Encoder/02_Map_signed_to_unsingned/codegen/"
          "signed_to_unsigned/fixpt/signed_to_unsigned_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.0639583333));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("signed_to_unsigned_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/01_GR_Encoder/02_Map_signed_to_unsingned/codegen/"
          "signed_to_unsigned/fixpt/fxptmp/signed_to_unsigned_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.0648263888));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("jJMnLaYONdq53upU9kMRbH"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
