#include "_coder_stage_b_predictor_qr_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59cd53d34014df96a20504eb4187f1849e3c5118ea4caf144a07a1d091aa741c27"
      "94749b46f245fa61f1e48c176f7af4e8d1a347ff048e1ebdf87f7834"
      "6df3dae49947c257c59237b3ddbcfc36eff7deeee6eda6cb22ebf908636c86f5e4c76caf"
      "9eb6f5845d47995b301eb1eb18d241c66d641ae11fed5ad4b5066f37",
      "7a8a565679ff4959339a8de291c1eb9662f2baaeb478a58b546585176595ef3895ad8ea6"
      "ae39a0bed2813ad72b352e1eec345566d6ea030f15a7d2ef8f3d22de"
      "18730bc6b1e0fec0ed80efc319f9c0fe431f3ec0eb8db2c4857dc1307945161bba291c9a"
      "c21bb36c18dc14aa72db68b8fdfa49f0de413c9837627b9e5fd9dee9",
      "e9376c7e53d6a481fd36611f7446e037102fe6077c7670eb57d46ee72cfdf94ff004ed7f"
      "83f02381f097d957c9fc7271733933b76aca2d9e5c5814724f85ac26"
      "ea156e26df0aa2aeee275b8bc98e2e712de93560c9ee407942eeb19c57fde6f3ed80f151"
      "fd3ccde2ddfafdd2e3834e3d2c3e90ebc247bd2741e7e73d822f81f0",
      "74eec9c26b4daf974b4ba5ecf3b6b2964b8999ccc08f820f8f9f1f8cd087657fd4dff377"
      "e78cefbe4f7c807bfa748dd60fb8063f8e099ea0fd5e23fc4820fcd2"
      "e755b86e8c14df79d78dbb045f02e1eb07d9aa52dace149552212d66d753875277604765"
      "ddd8239ebfaadf030f7cf800a77380a0e892c44de4d7a8e6f331e6ce",
      "e7549c41fbbf45f89140f845e6f3aaf5a31a27a4757b48e7d5e1e5a38d5498df2f936f58"
      "df05cfe456a5b071b8daaa1a526ab3b1956fe6ea7c2dccef58c2fc7e"
      "35f37b8c85f9dde95f98dfff0fbe30bf5f8cfddd29efe72702daff3de96d3f8a7086ce55"
      "8e27bced063d57a1e60b9cab4c201c74c8c320e04f9af0e7f4f9dd6d",
      "a773bef2c2fe4b4a70f01dc7bdf9fcc615c7458debe7c8c9cf53f6d39193ed4751bb987d"
      "2f6d955dab7cb1caac85cd39ca23ab94b5a3fe9a47091e7be0878275"
      "5cf039c6184de58a8bba8e12f7c788fb38f760be0547e3198483fecdaecf9a4727918edb"
      "17101e2574d837dcb4eb0ad35993ed338571abe84c62321359d9ba76",
      "fbfffd9cfe4ff9f8bf1bd07fb003fe73a65ade732b8e4af7779e55ad08fe8e04e2a811ef"
      "4fd038a87d28b48fa3f70cc701ab1e8e63ea947590b8bddb0cf7aedf"
      "fff441fb9d3a6f87f67308c7fd0ed25f7f8979e097a7b15dca3e9c8b9c751d64840eebe0"
      "55e7df23ecdff2e1f7ebdf7162df188ee7e5f2c789fe0dba9ffc4ad8",
      "8f221cef273f1176ffd57e12e40fd5cde1c3",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9296U, &nameCaptureInfo);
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
                emlrtMxCreateDoubleScalar(6.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/01_GR_Encoder/z_comb/v1/codegen/stage_b_predictor_qr/fixpt/"
          "stage_b_predictor_qr_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.6933680555));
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
          "Drive/01_GR_Encoder/z_comb/v1/codegen/stage_b_predictor_qr/fixpt/"
          "fxptmp/stage_b_predictor_qr_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.6956828703));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("OA7Fulr24dFgUhe1mTSxa"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
