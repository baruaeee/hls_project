#include "_coder_golomb_rice_decoder_top_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced5acd6f1241141f28ad6d6a5b3c686aa209074d3c958251db9b142aad29d2144cab"
      "46b70b0cb085fd70d952b871d35bbd9878f4a0897f9217931e3df6e8"
      "4d17d881e585c7acfda00ddd696667dffe66dfef7decbe99764b3ceb090f216496b49b76"
      "bb3dce58b2df1abda4b741dc638d3e20b3366e2133003fb4c6acaa18",
      "b466b405459469e74e49d1f68d745da31553d069452d5769ae85e4a5324d4b324dd98517"
      "4d497e66833a42136a9e478b345b4aedcb442f56ba1696ed42271ebb"
      "88bf3ed2db200e1b8c079cc7f83e9e908fe9bfcfe16378412dab7246d0a52c157234abe6"
      "a82e18aa261ce8a2a699e779a9a61936bb7e22bc37000fe4f5589627",
      "a2c9545b9e68c91543979442577f0dd1cf6482e0138017f2337cbe7be997d79a67efcc8e"
      "6384c769fc0f814cc03c86bf597d1b4c44d21b9195404c97aa34b818"
      "16e25b42ac9d8aa0390a61e1a5a289d992998da8582e09a560f59150160daa64eb4228d8"
      "9c58a04a10c964b095410cedcdf382cc7ddee71cfa8fe561864cb6c6",
      "bfdfc2a5e6382c3ed6ae0a1ff61e397d7e6f217c7e80af55c2c99dbd642921be2f26c3f1"
      "e7f5ccf6fa46bc6bc7268787670741e461e9bfea75a0714affef72fc"
      "673866d755597fd839b3e337c2e334ee1f103bfc00bfe8e7ce5d77468b6f58eb4e2cb4f9"
      "4aaf2e6fecd19d4c31965ecd47f79e44564667ddd945eebfacbf6fdc",
      "e3f0317c601d10ca6aa14075bb5da35aefc7486fbdff83f0388dff67c40e3fc08755eff3"
      "e641d606977d2bdd66f51f5ebd7af7ddadffe7c977dafa7f13e1f303"
      "3cb11c7abdb2a94a07a9d0e3b5f58896dbaac5d3c4adffb0b9f5ff72d67f1f71ebbf5bff"
      "478fcfadff67a3bf31ddfffe2987fa03d3fdf57b014ec0779fe3a9fe",
      "7a9d7ef7c19e17f6dd670ae04c66759ab5cef38bd8f3fff5bf574ff3fbcfb6f5372fc1c6"
      "773cd99f8f9757e81796d72f9ec1f763fa973c83f57bc13c9f756dc9"
      "ec3b66ff6af679130bd8fa03b38b4abdb326620de69ef1b30e65d8e17796319caac72fec"
      "dc8b5c1f43aec3da03f9166d936701cedb8738ada3734086f36b00f7",
      "0299f9c0f615d790719f484421067948c2a44c545230e52c11cdf34152d7cfa353fac97b"
      "5f1a0efd64e509f393129964cc63cefc691e1748def4c6b9c7ccdfa7"
      "c8fbe8d4df3b1c7f8f38feb25594e7ef79c7e3ace2d940e2e5349ed8ff0db0f90180c378"
      "b2d659a791fcf2ea39d48be9d738f763fa79fb00b65e5e76fe5d44ff",
      "750e3f2fbee3c8fed2cde7f9f24f9e707fc2f4fd40f47b010ef79d9f10bd17b5ef64ed1f"
      "9a8e2738",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9496U, &nameCaptureInfo);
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
                emlrtMxCreateDoubleScalar(4.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/02_GR_Decoder/Dec_2_Unpacker_Calk_k/v5_latency_1/codegen/"
          "golomb_rice_decoder_top/fixpt/golomb_rice_decoder_top_wra"
          "pper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740344.7540625));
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
          "Drive/02_GR_Decoder/Dec_2_Unpacker_Calk_k/v5_latency_1/codegen/"
          "golomb_rice_decoder_top/fixpt/fxptmp/golomb_rice_decoder_"
          "top_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740344.7551620371));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("WXvAiZSxpczPNyOniulqoD"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
