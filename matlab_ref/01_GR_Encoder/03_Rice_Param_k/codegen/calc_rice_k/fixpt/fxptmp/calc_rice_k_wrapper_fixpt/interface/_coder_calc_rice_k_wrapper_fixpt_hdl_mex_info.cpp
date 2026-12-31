#include "_coder_calc_rice_k_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59cf53d34014de96828002e5a0536f1c3d11a0ead463a9c028542365061c75d29a"
      "6edbd0fc9aa4c5c289ff408f1e3d72f4e8c9f1c8d1a307fd5f4cdbbc"
      "923efa48a4b420e4cd6c372fdfeefbdedbddbcdde9b2c8b36c843136cddad248b4eb2957"
      "8fbb7594750bc6236e1d433ac8a88b4c21fca35bcb865ee38d5a5bd1",
      "0b1aeff45474b35edbda37b9ed2816b70d758f175b484951f996a2f19c5779d1d4b4550f"
      "d4519a50f33953e1723557d79855b14f3c54bd4a673cf244bc31d62d"
      "18c782c703b703bec373f281fdfb3e7c80cb0555962c45e65255fa60154c935b52496998"
      "35e4cf2f826f16d9c77c11d7e36ce665aead8fb574bb66297ad9b3de",
      "08fba033021f43bc981ff0c4c9ab3f51b79db7801fc7044fd0712f127ec411fe66e59d90"
      "4d6f6da497e79e5aca1e171616a5b54d6945978d22b78485a4b4d99c"
      "14b1601534a92a34df96b92e78a64b684d93404ee0bcc698fffa9d09181735be536cbc55"
      "57adc5ea30f9406e0a1ff57d045d97f708be38c24b0f53c9d707c97a",
      "26a7da7adab45fd9cf37c4e5133f441f1e3f3f18a10fcbfe75fdbefb5d1fb348c77101ee"
      "75e726ed13f00c7efc2078828ef75bc28f38c207b28e2e617ff89e7f"
      "14ee0f03e4ebf7fbbf4bf0c511ae1f88fbd927e2e3cd6579bdb65431443159e5ecfaec0f"
      "79a2ffa0cef9fdce5b02e9980ff0539fbfa41ae532b7ae7bde1e61dd",
      "79fb27c11374bc77093fe208bfb0bc5d727e34f374fa76e7af9dc58797777e97c33c3e48"
      "be619df3d3eb6aad216f2ceda61f2e6daf14574bbbf65a2e13e6712c"
      "611ebf1a793cc6c23cde94308fff1f7c611ebf18fbc793bdfb4f04b45f99ec6d3f8a7086"
      "ee3f5213bded06bdffa0d60bdc7f4c201c74c8bf20e0cfd1786fbe7f",
      "cfebdd769af720dbeedf4a92872f45f0f9cd2b8e8b9ad7cf91b3fb53f65391b3ed4751bb"
      "98fb2ee5941da77c714ac2c1e63ce581530afa7e67afa304cf3df043"
      "c13a2ef8de6184a6ea8a8b7a8e12ef4788f738f760be054fe3698483fed5adcf9b472791"
      "8edb8b088f123a9c176eb9759119accede339571a718accc1426b382",
      "f3dcedffb73efdbfede3ff4e40ffc10ef8cf99e678cf9d388aaddf79567222381d89df39"
      "2f681c3348c7ed1b08c771c01ac371801e249ede6d58579c877dc649"
      "dd4343fb399f38413afb1d91b7fcf222b64bd9377dfa53f6fdf653d877ae3a7f9eb07fc7"
      "87df6f7c4789735a389f83e51f3fe73e0ff68e08fb5184e3f3db27c2",
      "ee659ddf40fe02f2639fa1",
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
                          "Drive/01_GR_Encoder/03_Rice_Param_k/codegen/"
                          "calc_rice_k/fixpt/calc_rice_k_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740343.8456828704));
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
                    "Drive/01_GR_Encoder/03_Rice_Param_k/codegen/calc_rice_k/"
                    "fixpt/fxptmp/calc_rice_k_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.8484722222));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("UVRBOO1ZP8Ta1eqZpIUQWE"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
