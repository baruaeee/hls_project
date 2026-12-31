#include "_coder_calc_rice_k_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59cf53d350107e0d050105cac5a9378e1e1c52742abd16caafd12ad28e808e8690"
      "beb6993669266da170e22f5067bc78f4c8d1a327c723478f5efc5f4c"
      "da6c49972e899416842cf3f2baf95ef6db7def65f70d61a1b574883136c95ad288b6fa09"
      "478f38bdc03a05e321a70f231d64d8412610fed1e9958a5ee38d5a4b",
      "d1658db79f5475a35ecb1e18bc6a2926af56ca7b3cd744f26a9967558d67dcca0b5bd396"
      "5d505bb121fbf762912ba54c5d6366b17aea61d9adb4e763878837cc"
      "3a05e358f07ce071c07774413eb0ffc0830f70452e2b92a92a5c2a49fba66c18dc94f26a"
      "c3a8217f7e137cd3c83ee60b391ea7175f665afa4853afd64c552fb8",
      "f61b611f7446e0238817f3031e3dbdf54770c6b91bf87142f0f89df73ce14704e16f97de"
      "89e964f67972612665aa7b5c8ccd492b1bd292ae5472dc14634fa4c7"
      "d286bd2cebb2296b5249b4ef17b82eba164c6c2e94482ee1ace6bd7fa77cc645cdef041b"
      "6df6f28778c9ee07c507725bf8a8f7c3efbebc4ff045105eaca4ccf8",
      "66aa6ac872e2f0b55c5d59aa67e7174ffd58f7e0f1f28311faa0ecdfd4f7bbd7fd318d74"
      "1c17e06e676e539d80dfe0c74f82c7ef7cbf27fc8820bc4ffb68e0f5"
      "e1d1e7a03ef4936f50f521ff2a6dcec7369fc5933cb6bc10cf2889d4a1be7a73eac30ef1"
      "7cbfcef9bdae5b14e9980ff0332fbf54ae140adcbce9797b8875e6ed",
      "5f048fdff92e137e44107e89793b6f5d34e36cfa7656d0cee283cb3b3f823cde57be41e5"
      "71f5cdb69accc5f75756b3d9b5f9b54375dbdc5597833c8e25c8e3d7"
      "238f875990c76d09f2f8ffc117e4f1cbb17f32defdf9319ff68be3dded0b0867e8fb4762"
      "acbb5dbfdf3fa8fd02df3fc6100e3ae45f10f0e778b43bdfbfe7f54e",
      "3bf677904de79f4a928b2f41f079ad2b8e8b5ad72fa1f39fa7ec2742e7db17d0b8b0732f"
      "61b52dab7db55ad4c2665ceda1d564fda05deb28c16b0ffcd0b08e1b"
      "feee30445375c445fd1688fb43c47d9c7b305fcc357812e1a07f73fa8be6d171a4e3f1eb"
      "0817081dce0b779cbece54a6b31a9b634fadda5d61054b5798dcaee3",
      "e0fff71efdbfebe1ff964fffc10ef8cf99c676ad6bcefab3afb32c6f45703612af739edf"
      "38a6908ec737108ee3803d86e300dd4f3cddc7b08e388f7a8c93fa0e"
      "0de3673ce20469d73b226f79e5456c97b26f783c4fd9f7aaa75077ae3bff0e61ff9e07bf"
      "d7fc0e13e7b4603dfbcb3f7ac13a0ff68e09fb02c2f1f9ed1361f7aa",
      "ce6f207f01cf2ea281",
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
                          "Drive/01_GR_Encoder/03_2_Rice_Param_k/codegen/"
                          "calc_rice_k/fixpt/calc_rice_k_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.9626041667));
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
                    "Drive/01_GR_Encoder/03_2_Rice_Param_k/codegen/calc_rice_k/"
                    "fixpt/fxptmp/calc_rice_k_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.9784953704));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("L0wiKve40aTvJAkoo1sDUB"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
