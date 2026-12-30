#include "_coder_golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced5a4f4f1a41141f10add6aaf4d2d843130e6dd2932824adc7e29f1a5a512390629a"
      "664418d60dfbcf6541f4e4a1871edab4e9a9e9c9638ffd16fd0abd34"
      "e9c7e8b10becc0f2c263b66a91e08e1966dffe66deefbd79bbf306461248a602849059d2"
      "2adfefb7da19470e3b6d90741788079c3604645ec61d6406e01f9db6",
      "a06b16ab5b2d41cbabac3d52d68caa95393158c5164c56d1951a2b369192acb08cacb2b4"
      "5bd86a48ea7317d4161a50e37af59015cae9aa4accc34ac742c52db4"
      "e7631ff13744ba0bc46181f301fb71be7717e4e3fa1f09f8382ee98aae1e50532e305a64"
      "05bdc84c6ae9063d36f386615f97e4ba61b9ecfa89f0de053c9037e0",
      "589e5add4eb7e489a65cb14c59933afaeb887e2e13049f00bc909fe3f39d5bbf824e3f77"
      "e5767005179dffaf881d6180bf5e7f134d25329b8995c89a29d75874"
      "31463776e95a2b1451bba5719ad58c7ca16c476335af94699966d3b174b4f684964c5da5"
      "86c96ab462e525166d8c91981645821a6d061343bb43bea0b6ec133d",
      "ff731ee7038bcb0c996cb63fdec7ca83e4e3e5a6f061ef95d7e7f91ec2170678bcbaacb1"
      "a5bdd3ad43c35c570ac5eacbf55c69ad63c78e8047640741e441e9f7"
      "d785eef93843fcf53a1f0f04f3c171ccb89b929ff835b7e30fc2e375de3f237684013e44"
      "cfa19f9746906f5079299b4a4a5b3bd6d3cce6113b5292dbd2b1b9bb",
      "b2313a79691f193facdf4f1e0af838de7731a08a2e49cc74db35aaebff18b9daef27e788"
      "1d61805fc3fa5fb23f54a37f1a7022bfa00e6add7afbc1cf03ff936f"
      "507920776c18da527d2f9eabd45e2412b154f234bbb9e2e70158fc3c309c792044fc3ce0"
      "e781d1e5f3f3c0d5e83f9fee3d7ecaa3fe67d3bdf507014ec0b951f8",
      "766fbd5ecf8db0e7859f1b4d019ccb7cbde6a5fdfbd4546fbe7fcf03dd7a1ae747af9c1f"
      "c6a88b2f8cf089e20afdc2e2fa0559ef45715d0ef4d71f04fd42cebd"
      "65bbe6482b0fccdb58c4551fdb35af9db473235660ec393faf5086159ed38ce1545d7e61"
      "d741e4fe18721fae3d906fd1d57916e0a2fd88d775740ec8b07f1de0",
      "4120731ff8fee216d256894c34629138891185e844b2e502c9dbd7fda48e9fbf2fe9a7e8"
      "7d39f3e8275f9e303f1951c981fd59b4ff1a9f0ba4647be3dde3767e"
      "44de47affe4604fe7200f397bff7227fa73df6bbecbcf41e7f59ade2f306aff38dfd5f02"
      "ef1f01389c6f5eda791c89bf68bd877a31fd86603ca65fb44fe0f974",
      "d8f9f711fd7704fca2f91d47f69f7e3cff2fffe405f72f5cdf37447f10e0705ffa09d17b"
      "5dfb525efe02e04c3e0d",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9592U, &nameCaptureInfo);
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
  xInputs = emlrtCreateLogicalMatrix(1, 4);
  emlrtSetField(xEntryPoints, 0, "QualifiedName",
                emlrtMxCreateString("golomb_rice_decoder_top_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(4.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(5.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/02_GR_Decoder/Dec_3_Unpacker_Calk_k_US2S/v6_from_prev_stage/"
          "codegen/golomb_rice_decoder_top/fixpt/golomb_rice_deco"
          "der_top_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740344.6823032408));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("golomb_rice_decoder_top_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/02_GR_Decoder/Dec_3_Unpacker_Calk_k_US2S/v6_from_prev_stage/"
          "codegen/golomb_rice_decoder_top/fixpt/fxptmp/golomb_ri"
          "ce_decoder_top_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740344.6844907408));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("TftOEUMFGTFnQMV5gb51XG"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
