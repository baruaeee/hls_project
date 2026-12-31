#include "_coder_golomb_rice_encoder_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced594b4fdb4010de8440a13c9a5e2a7a4b6f3d91208aa04748287d9040092a952ae4"
      "8464edb8f14bce838413c7deda23c71efb2baa1e39f658a942eacfe8"
      "b14ee209f6c8834d4ad212b2d2663dfe76e79bd9b167d759167a910e31c6e658a77c9bef"
      "b4b3b61cb5db3073178c87ec36826428e336328bf08f765bd0b52a6f",
      "543b8296577977a4ac19b5ea5ed3e0154b30794557eabcd8464459e17bb2cab34e21d392"
      "d4670ea82bb4a0d675b2c40be56c4d6566a97261a1e214baf39123fc"
      "8d3077c1382e783e703fe0fbd0231fe87fe4c307b8a42bba7a289872810b5c2be8456e0a"
      "4766de30ac56941b4615d9f583e0bd8f78306fc8b63c9ddcce76e489",
      "b65ca99ab2265de86f10fa4166043e8178313fe0f317b7cec3763f67053bbe133c41e75f"
      "23ec8822fcddc6413cbdb6b7b5b61e4b99729dc7138bc2e6aeb0d109"
      "45fc582858e189d797e32d59e25adc2360f176a0bc1077281754ffe7f95e40ffa8799e65"
      "93edf6eceb72b9d50e8a0fca6de1a3de93a0cfe703822f8af0fcfa4e",
      "79bdf23295a96d3f9533155129ef379aa90b3b767c78fcec60843c28fdc3fe9e9ffca57f"
      "0f7dfc03dccba8dbb47ec035d87146f0049d7791b0238af03e3f5703"
      "5f370e7e8ed68d7ef20d6addd84d881a3797cc663a595b4cadc899a5f7e2617278d68d1c"
      "31be5fdf03273df281fe980f1fe0641210145d92b839ec797c8cb9f3",
      "38e567d079af2299a17e805f631e17ad1fd5a0d3b91dc956561f5c1e7a723ecaebfde41b"
      "545e979e672543d15f6f96b53747e2d6ab95e38a511fa2ef811c317e"
      "94d7dde5a6e5f5081be575a77da3bc7e33f84679fd7af4ff9ef61e3f1550ffe9b4b7fe30"
      "c2193a4729ddf5d61bf41c857a5ee01c650ae120431e86d2cd7b53de",
      "7c57cfef6e3dadf3947dfb4f28c1c15722f8fce28afda2e27a1aba7c3ca57f3574b9fe30"
      "ea17b1efad5af5ad553f5b75dec2628efad8aa79add95df3a882630f"
      "fc50b18c2b3eb718a3a95c7e51d761e2fe18711fe71ecc9770749e4378f77cd16e7bcda3"
      "331e7639fbe7101e4632f806fb863ba82d329dd5d8215318b7aace24",
      "26b302cb5bd76ec9ef7fe4a0fecc2119f73702fa036908fbc3996a79c32dbf8aeddf0526"
      "5a3e5ce699dbae5fc47b16d4bf848f7f27e87dc4fe413fca3fbffb41"
      "dbdee7ebba460cf62e8eb9df7749d07853e7ffd03f86701c6f28ddfd01f1fcf9ad23582f"
      "a51fdeaf5ed76946c8b04effeffc3942ff0c7397abceef38b1af1dc5",
      "b3bffc933dee8b40df17427f18e178bffb89d0fbaff6bb50fe009d82f53b",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9440U, &nameCaptureInfo);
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
                emlrtMxCreateString("golomb_rice_encoder_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(3.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(10.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(xEntryPoints, 0, "ResolvedFilePath",
                emlrtMxCreateString(
                    "/MATLAB "
                    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/"
                    "fixpt/golomb_rice_encoder_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740347.1060185186));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(xEntryPoints, 1, "QualifiedName",
                emlrtMxCreateString("golomb_rice_encoder_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(xEntryPoints, 1, "ResolvedFilePath",
                emlrtMxCreateString(
                    "/MATLAB "
                    "Drive/01_GR_Encoder/z_comb/v5/codegen/golomb_rice_encoder/"
                    "fixpt/fxptmp/golomb_rice_encoder_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740347.1961574074));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("CAYimp3kxjJe9jkfQiu7lB"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
