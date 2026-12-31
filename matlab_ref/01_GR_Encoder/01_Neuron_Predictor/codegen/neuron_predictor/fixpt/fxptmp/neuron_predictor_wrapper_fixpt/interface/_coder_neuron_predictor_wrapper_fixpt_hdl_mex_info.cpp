#include "_coder_neuron_predictor_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[8]{
      "789ced594b731241101e08897998881eac5cb4529e2c0f01aa8ce2319267197023b11293"
      "b2360486cd1af6510b8bc453fe811e3d7ad3a3478f1e3d7af462953f"
      "c19fe002dbb0347466cd0331d9ae1a667bbed9feba67869e8161a1d574883136c59af26d"
      "ba594fba7ad4adc3ac53301e72eb08d241865d6412e16fdd3a6fe815",
      "5eab34153da7f1d69baa6eda958d4393971dc5e265a354e5850652544b7c43d578d6ab64"
      "ea9ab6e4815a4a1daa3fa7f679fe206b6bccda2fb73d2c7995d678ec"
      "12f14658a7601c0b1e0fdc0ff88e4ec807f66f0bf800d7b96d19ba6c5abca0e62b8625bf"
      "b672a6c92db9a8d6cc4adb9f1f04df75641ff3855c8fd3a9a7d9a63e",
      "d2d0cb154bd595b6fd1a611f7446e0238817f3033edd6efa1976fb798b284ebfe36e117e"
      "4411beb3f832969edf589b7f3cb360a9551e8b27e4e567f2a29e370a"
      "dcaa6b99e6cc483033b13aa2703d86a72cd698aaaee6ce999cd59abca2f57ccd679cd478"
      "4fb2d146fdf15ee2a09f7c2097858ffabef85da73709be28c21faeed",
      "d907996c7561ae68ae269ff3a464649ea4da7e48021e911f8cd0fb65ffb27cdffbb55eba"
      "bcba24fb083c831fdf091ebfe3fd8af0238af03eacab7fb27fdcd9be"
      "1fec1fe7c8d7af7cf0a85cab2c9513eb2b6faae9452db59d5ea8c637972fcefeb14bbc3f"
      "a8bf0b6e09f800ef9d05e492a128dc62173f9f0fb1b3fd5d50433a43",
      "fd003ffb7c5e743e349348ebee84ce6afdca43f24e90d7cf93af5f79bdb6fda294b46d49"
      "b11389f8d283a432b77eb812e4f52e09f2fa60e5f5080bf2bad7bf20"
      "afff1f7c415e3f1bfbbfc67bbf3fe6d3fed1786ffb618433749f228df5b6ebf73e855a2f"
      "709f328670d0210f83803f5f477bf3fd7d7eefb453bf57d974ff8892",
      "3d7c12c1279a571c1735afef43c7bf4fd94f868eb71f46fd226e5bd2295b4ef9e0946907"
      "9bf194bb4ec9e987ad3d8f123cf7c00f05ebb8e07b8c219aaa232eea"
      "394cb40f11ed38f760beb8a7f314c241ffecd627cda3e348c7fd258487091dce0d57dcba"
      "c00c66b33d5662dc29065398caf22ce73c77faffe594fe4f08fcdff2",
      "e93fd801ff39d31cefb91347a1f139cb8a4e04dd91401cbf4f19c70d411cef0471c05ac2"
      "714ca0da4f5cbdfbf46e159dbffdc64fdd7743ff1941fc20ad7c49e4"
      "3351bec47629fba6e07dcabe689f85fd68d0f97709fb5705fca2f11d26ce6fc17c9e2fff"
      "e809f77fb0f789b01f46383ed7415e1b94731dc81feae5ceee",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9168U, &nameCaptureInfo);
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
                emlrtMxCreateString("neuron_predictor_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(xEntryPoints, 0, "ResolvedFilePath",
                emlrtMxCreateString(
                    "/MATLAB "
                    "Drive/01_GR_Encoder/01_Neuron_Predictor/codegen/"
                    "neuron_predictor/fixpt/neuron_predictor_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740343.6330439815));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("neuron_predictor_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/01_GR_Encoder/01_Neuron_Predictor/codegen/neuron_predictor/"
          "fixpt/fxptmp/neuron_predictor_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740346.0529513889));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("s7Mut6uVIZHvzT0iO9n9mH"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
