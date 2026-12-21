#include "_coder_golomb_rice_encode_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced5acd731231140f94d67e8be3e8e049c6534fa55a75da2342ab9d815a07aace38ce"
      "1696b0dd29fb31bb0bb437bdf5a6c71e3d7af4e89fd0a3c77af0fff0"
      "68800d2c4f1ed9d216916e986cf2f24bdeefe525bc846e49682b1b22842c9256fa166b95"
      "0bae1c75cb30e94e100fb96504c83c4dbac802c03fb9a56ce80e3d74",
      "5a825ed0687ba4aa9b55277f64529b0916b58d4a8d969a4859add0bcaad19c57d86e48da"
      "a6076a0b0da8514fed53f92057d588b56f772cac7885b63ff690f946"
      "487782384cd01fb01fe7fb30201fd71f17f0715c312a8656942c55a612d565a344a5ba55"
      "304d6a4965f5d074b83d6708df2da01ff2855c8bb3a997b9963cd594",
      "6dc75275a533df43443f9709824f015ec8cff158a7e957d8ede7cddc8e1f088f5fbf1b88"
      "1d5180bfdb789fc826f399e4b378da526b34912e3852cad04c294d65"
      "5624369a8b61256a8f128d8a42f5c4df6b9568ae510fa07b119735e13ebee9737e989f17"
      "c874b3fc78367bd02887c5c7d375e1c3be277ef7e75d842f0a706565",
      "55de7cf23c9dac15cbf503bbfa3a93db2da43a76ec0878447610441e96fe71ff9e5f749f"
      "c4800ce7c7f11e265d8b7383d7b91da7088f5f7f2b881d51805ff57e"
      "0ace8bf1e2bb681cb883f04501beb36baf5b8f93c95251b1b65fa4ede486565a27e3735e"
      "ec21e347f5fe7f5fc0c7712c0448154351a845c63d8e4f90ee388ecd",
      "d3afdfab881d51805f6a1c2fb3071b22584b16d5871787e67f0671fd2af986f53b20537c"
      "5593b7b2aa535fdfafe7d75653b2bd994907711da620ae8f565c8f90"
      "20ae7bed0be2faffc117c4f5cbd11f9bef3d7ec6a7feef73bdf587014ec07b93e3d9de7a"
      "fdbe37c1f60b7f6f3203702ef338cc13b7e7f74c6fbef3c7f76e3d8d",
      "f7276fdcbf3d491ebe63844fb4ae705ed8ba9e84fa8fc7f4af85faeb0f837e11b76d8de5"
      "b72c7f6139c6b0b8272fb15cd08fda671e96e0da737e9ea10c337c5f"
      "31815375cd0bab8791f609a41dc61ec8b7e2e9bc08f0f63e74cb41e3e8ed1e7679fb9f00"
      "3c0c647e5f98444a8edf006595a844270edb07fd6a0fc95352210651",
      "982c9302ab774b1d3f2c21fbd7af1fee09fc700a70cc0f738212fa81128d14d9b3c43e8d"
      "e73229b3d95dbcb5bfd73a7e332fe8b70702bf45417c807ee3f1e5bc"
      "7e1b257f0eb202a2df2d7efd8ffd3f00ef1f0738f43f4fedfb03b21f44e70cd48be93705"
      "e331fda2fb093fc7479d7f0fd13f2fe017f97712b9f706eb79b5fcd3",
      "03de9bb8beaf88fe30c0e17df833a2f75fdd8779fa034e50f500",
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
          "Drive/Dat_Comp_Decomp/Encoder/v2/codegen/golomb_rice_encode/fixpt/"
          "golomb_rice_encode_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740314.5659375));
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
          "Drive/Dat_Comp_Decomp/Encoder/v2/codegen/golomb_rice_encode/fixpt/"
          "fxptmp/golomb_rice_encode_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740314.5675462963));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("n96tG1UcxIxuYBvFC25TIC"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
