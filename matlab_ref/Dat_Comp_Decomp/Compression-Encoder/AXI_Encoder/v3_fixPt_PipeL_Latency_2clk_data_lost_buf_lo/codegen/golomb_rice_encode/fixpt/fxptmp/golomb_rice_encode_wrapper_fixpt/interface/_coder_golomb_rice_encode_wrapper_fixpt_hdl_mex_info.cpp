#include "_coder_golomb_rice_encode_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced5abd731241145f088989f910c719072b19ab540127a3629940623203460535a3e3"
      "5ce0b21c67b88f390e48ac2cd36999191b4b4b4bff84949636fe1f96"
      "2e700b774f1e7b210691dc6696b7ef7ebbeff7f6edf276930b096de742849025d2295f63"
      "1db9e8e851478689b7403ce4c808d07999769045807f70a46ce8363d",
      "b43b8a5ed46877a4aa9b75bb7064d21a532c5a33aa0dbadf46ca6a9516548de6ddcae396"
      "a66dbaa0aed2825aed7485ca07f9ba46ac4aade761d5ad74e3b187cc"
      "3742bc05e2b0c078c07e9ceffd907cdc7e5cc0c771c5a81a5a49b254994a54978d7d2a35"
      "ada269524b2aab87a6cdfdf981f05d07f6215fc8f13897dec977f499",
      "b65eb32d55577af33d44ec739d20f80ce085fc1c8ff51efd0c3bfddc95fbf11de1f11b77"
      "03f1230af0d71b6f12b9b542766d3d9eb1d4064d648ab694363453ca"
      "509989c4467b31ac446335d16a28544ffcb95689f61af501bc8bb8a209f7f1359ff3c3e2"
      "bc4866db32b9327fd092a3e2e3e5b2f061df13bffbf326c21705b892",
      "5c9537ef3dcaac354ae5e641adfe229b7f5e4cf7fc7822e011f941107d54f627fd7b7ede"
      "7d12033a9c1fc7fbb87429ce0ddee67e9c223c7ee3ad207e44017ed1"
      "fb29382f268b6f54e7c57a5a4e962befdee65e3d7896dfb152bb4d656b636b72ce8b3d64"
      "fcb8deff6f0bf8388ea500a96a280ab5c8a4e7f129e2cde3d83cfdc6",
      "bd8ef81105f85fcde365f6c18608d69265f5d1e5a14f415ebf50be51e5f56ce96943dece"
      "a976f361a55948ada6e5da663613e4755882bc3e5e793d4282bceef6"
      "2fc8ebff075f90d7ff8efdd842fff1733eed7f9bef6f3f0c7002de9b1c5fed6fd7ef7b13"
      "6cbff0f7267300e73acfc3bc707f7ecdf5e73b7b7ef7da69bd3f79e9",
      "fced4972f11d237ca27585f3c2d6f52434783c663f151a6c3f0cfa459c6729567759fdcc"
      "6a8c6171575d66b5a81f75cf3cacc0b5e7fcbc421d56f8be620aa7f2"
      "cc0b6b8791e753c873987b205fd2d57909e0dd7de8c861f3e88d3e7eb9fb9f003c0c747e"
      "5f984624c7af0059272ad189cdf6c1a0d65d729f54894114a6cba4c8",
      "da5ead17876564fffa8dc32d411c4e018ec5615e20611c28d148897deeb39fd6e70a29b3"
      "d99dffe9e0a8f5e2669e336e7704718b82fc00e3c6f3cb59e3364ef1"
      "1c660544bfb7f88d3ff6ff00bc7f1ce030febc74ef0fc87e109d33d02e66df148cc7ec8b"
      "ee27fc1c1f77fe3dc4fe82805f14df69e4de1bace7c5f2cf0e796fe2",
      "f6be20f6c30087f7e18f88dd7f751fe6e5375cb8f339",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9456U, &nameCaptureInfo);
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
  xInputs = emlrtCreateLogicalMatrix(1, 6);
  emlrtSetField(xEntryPoints, 0, "QualifiedName",
                emlrtMxCreateString("golomb_rice_encode_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(6.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(3.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/Dat_Comp_Decomp/Encoder/v3/codegen/golomb_rice_encode/fixpt/"
          "golomb_rice_encode_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740314.8198148148));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("golomb_rice_encode_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/Dat_Comp_Decomp/Encoder/v3/codegen/golomb_rice_encode/fixpt/"
          "fxptmp/golomb_rice_encode_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740314.8210532408));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("pMKFZpUrcdK4V9QWrGsUWG"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
