#include "_coder_neuron_decompressor_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59cd6f1241141f28adadfdc29898f686372fed528da63d226db546fa61496b3406"
      "901d605b7697ec2e947aeac5c48bd1c48b89971e3dfa27f82778f4e2"
      "dda3373dbac03ed87dd9d7d9a2a54a99649879f39b79bff7e62d6f168685d65221c6d814"
      "6b95ec6cab9d74e4a8d38699b7603ce4b41124431976904984bf71da",
      "bcae59bc6eb5042da7f2f64a45ab54adf461859bb66070532fd7b8dc440a4a99a715956f"
      "bb85f586a4aebaa0b6d0801afd6489e7f7b7ab2a334a66c7c2b25be8"
      "ec07e16f84790bc671c1fb81e701dfab2ef940ff75011fe01aaf1aba9691795e572bf6ae"
      "9aba91393072950a373205a55eb1905d5f09de2b8807f3861ccb53c9",
      "8ded963cd2944dcb50b462477f9dd00f3223f011c48bf9019fe90c7d0b3bf3dc15ecf841"
      "f004ddffd7841d51843f5d7926a512e98789bbb16543a97169396765"
      "92762c32cbcd90488dfe5cab3f67f01a374c3e6771d392d6db91936a0b525e9779916b92"
      "4f3ca5661cfd106fa4e755267edea703fa4fc561928d36db0ff7aeee",
      "b31ef241b9287cd4f728e8f37b8de08b225cbe1fb7566e968cf55de5c9c2cedad64e3cb1"
      "b793ecd8b129e011d9c108b957fa2f7a1e38fa43ff6705fe03ee67d5"
      "453a7fa00f767c277882eefb4bc28e28c2cff7b91b9c3bfdc6d7ab7367ed91f2a0786b47"
      "2dee6d1ec8f9b49e2add5cacadf6cfb99325d69fd5ef8da32ef9407f",
      "4cc0073899053265bd58e446bfe7f921e6cdf3bf089ea0fbfe8eb0238af0dee5f982fd61"
      "eb1305ba99f57b97a77e0ef2fe99f2f52aefbfd84b2c6ddc5930b774"
      "357f10970febfbe6eda53efabd9125d60ff2beb7fc6f793fc206797f90f7fb8f6f90f7ff"
      "8efef8b8fffab180fabf5cf6d71f463843f73cc763fe7a83def350cf",
      "0bdcf38c211c64c8d350c09e2861cfe9f3bf574fe3be67d7f9972be3e23b1ef5e713c515"
      "fb45c5f57de8e4f594fec5d0c9fac3685ec4195bb4eb63bb1edb75c6"
      "c662ae7ac3ae39edb07d265205c71ef8a16219577caf32445379fca2fa61627c8818c7b9"
      "07f3c55d93a7100ef267a7ed368f4ef8d8e59e9f457818c9e0db086a",
      "2f39adcc745665cf5999714fbf6cf78b4c617996b3fbe2ff4d83fa338d643cbf8e70ca9f"
      "71d4823f9ca9b6070d5fe4e6e73c2bd85ef88f621f99cbcf28f17d0b"
      "ea27751ec1fc4f023f87057ee2f1eefd3ecd4af1fb7ed0fda1eef5617e4cb03f50dae72a"
      "112f51fec57a29fd15c17a4abfe8dc86f3ed5fe7cf12fa2798b79c76",
      "7f8789f7c1413ccf967fb4cbf709d0f791d01f46387e4f7c4be83daff74428bf019ed917"
      "c7",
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
  xInputs = emlrtCreateLogicalMatrix(1, 3);
  emlrtSetField(xEntryPoints, 0, "QualifiedName",
                emlrtMxCreateString("neuron_decompressor_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(3.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/"
          "codegen/neuron_decompressor/fixpt/neuron_decompressor_wrapp"
          "er_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740320.963275463));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("neuron_decompressor_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/Dat_Comp_Decomp/Comp-Decomp-reverse-test/Neuron_dec/v1/"
          "codegen/neuron_decompressor/fixpt/fxptmp/neuron_decompresso"
          "r_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740320.9643402778));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("S4XAzs2wRABB1emQvxt6z"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
