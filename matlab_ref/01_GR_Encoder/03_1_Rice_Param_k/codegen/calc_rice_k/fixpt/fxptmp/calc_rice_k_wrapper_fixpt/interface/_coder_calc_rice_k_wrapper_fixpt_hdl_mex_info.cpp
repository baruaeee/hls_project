#include "_coder_calc_rice_k_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59cd53d34014df86821405ca41a7de387a22a003f48a7c1446510632023a1a42ba"
      "6d336d3e4c5b5a38f11fe8d1a3478e1e3d7ae4e8d18bff8b499b57d2"
      "471f8994562c799dcde6e5b779bff776376f77ba2cb6b119638c4db0a6d453cd7adcd393"
      "5e2db076c178ccabe3480719f69071847ff26ad5342abc5e692a86a2",
      "f3d69b9a61552bd2b1c5cb8e62f3b2593ae2d90692d34a5cd274bee3575eb99abee6835a"
      "8a0bb9f7cb05ae1677aa3ab30be50b0f4b7ea5d51f0744bc71d62e18"
      "c782fb03b703bed36bf281fdc7017c80ab4a49956d4de57251aed98a65715bce6975ab82"
      "fcf945f04d21fb982fe679bcb9fc7aa7a98f34f472c5d68cbc6fbe11",
      "f64167043e8278313fe0a98b47bf05af9dbf801fe7044fd87ecf117e2411fe6ef5bdb8b9"
      "24bd5c7a3ebd626b475c9c9d9333dbf2aaa19a596e8bb3cfe43979db"
      "1d962dc55674b928bacff3dc107d032636064a248770460f9ebf9321e3a2fa779c8d36ea"
      "446dbee8d6fde203b92b7cd4f711765e3e22f892082f982bf6fcee4a",
      "d95294f4c91ba59c59ad4a8bcb177e6c05f004f9c108bd5ff607f5fbee767e4c211dc705"
      "b8df99bbb44ec03df8f183e009dbdf1f083f9208efd13c8ad68701e3"
      "ebf6fb7f48f02511ceadeafaae65ec7f7c61d6945c26fb743b5b95d8e0ac0f07c4fbbdda"
      "e7773b6e29a4633ec02f7dfc72c9cce7b93de8797b88b5e7ed9f044f",
      "d8fe2e117e24117e83793be75c74eb72faf646d0cde2fdcb3b5694c77bcad7af7dbef676"
      "5f5bcaced732eb92b4b1b871a2eddb87da5a94c7b14479fc76e4f138"
      "8bf2b82b511eff3ff8a23c7e33f6cfc73abf9f0869bf30d6d9be807086ce3fd289ce76c3"
      "9e7f50f305ce3f1208071df22f08f87336da99efeff37abb1df71c64",
      "d7fb5349f6f1a509bea071c57151e3fa2576f5fb94fd74ec6afb026a17f79ea59db2e794"
      "af4e4939d8b4af3c718a621cb7d63a4af0d8033f14ace382cf1d8668"
      "aab6b8a87b81783e443cc7b907f3cdfa1a4f201cf46f5e7ddd3c3a8674dc7e0be102a1c3"
      "7ee19e575799c60c5661736cc159bb4d9677749529ad751cfcffdea5",
      "fff703fcdf0be93fd801ff39d3d9a173cd3a3ff73ac3724e04972309dae7858d6312e9b8"
      "7d1de1380e9863380ed0c3c4d3b90d6b8bf3b4cb38a97368683f1d10"
      "27486bbd23f256505ec47629fb56c0fb94fda0f514d69ddbce7f40d87f10c01fd4bfc3c4"
      "3e2d1acfdef28f5e739d077b67847d01e178fff699b0fbaff66f207f",
      "009e8aa234",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9064U, &nameCaptureInfo);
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
                emlrtMxCreateString("calc_rice_k_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString("/MATLAB "
                          "Drive/01_GR_Encoder/03_1_Rice_Param_k/codegen/"
                          "calc_rice_k/fixpt/calc_rice_k_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.8934375));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("calc_rice_k_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(xEntryPoints, 1, "ResolvedFilePath",
                emlrtMxCreateString(
                    "/MATLAB "
                    "Drive/01_GR_Encoder/03_1_Rice_Param_k/codegen/calc_rice_k/"
                    "fixpt/fxptmp/calc_rice_k_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.8946296297));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("7YJ6t5fMIPIZTYLTBp6iTB"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
