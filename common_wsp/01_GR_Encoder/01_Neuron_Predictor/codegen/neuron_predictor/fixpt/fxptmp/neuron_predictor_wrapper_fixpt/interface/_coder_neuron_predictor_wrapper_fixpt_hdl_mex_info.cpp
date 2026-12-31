#include "_coder_neuron_predictor_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced59bd53134114df84807c08440b070b1d4a1a3960046289092823c44070001d2684"
      "6493dc90fbf0928ba1a3b4524b4b1b672c2d2dfd336c9ca1b472fc13"
      "dc24f7f2f192c79e283113eecd6cf6defef6deefbdddbdb70bcb7ceb9b3ec6d804abc9cc"
      "ed5a3deee841a7f6b356c1b8cfa90348071974907184bf75ea94a117",
      "79b95853f4a4c6eb6faaba6917774e4c5e108ac50b46bec4d35524a3e6f98eaaf178b312"
      "ad68da5a1354572a50e5399ce3a9e3b8ad312b576878986f56eae371"
      "48c41b60ad82712c783c703fe03bbd201fd8bf2be1035ce7b665e809d3e269355534acc4"
      "2b2b699adc4a64d4b2596cf8f38de0bb81ec633e9fe3f166f869bca6",
      "0f55f542d152f56cc37e99b00f3a23f021c48bf9019f6a347df73bfd9a0bf8f183e0713b"
      "eeaf093f82087fb17aa06caeec6cac3c9c8e586a892b916431113634"
      "3311e12951299567b1ca0baaa1df5bd553469a5b4ab4365931982ca5b4ac54902cd7153c"
      "914a7502db9a5be7775693adef49977153e33fce86abf5c7dce471a5",
      "ee161fc855e1a3be1fb7ebf616c11744f8f2c6917d1c8d97228b19733df48c876246f449"
      "b8e1474cc223f383117ab7ec5fd5efbf5beba7cd9f2bb2cfc033f871"
      "46f0b81def53c28f20c2ffdb3af3f697bee2eb567e58d8ce3d3033e1f9f597d1ada3ddfb"
      "0bdb4bfb73e6a3fed95f0e89f77bf5ef883b123ec03b7fff89bc91cd",
      "728bf57f7e1f60adf9fd17c1e376dcdf107e0411deadfc9e113fc2dab9d33cab752f3ffd"
      "f4f2fda5f2752bdf979fefe743b61dcbdaf3f3736b4ba1ece2d6c963"
      "2fdfb78997ef7b2bdf079897efbd7cdf3f7c5ebeff37f6cf463bbf3fe2d2fee96867fb7e"
      "8433745f131be96cd7ed7d0db55ee0be6604e1a0437e06017fbe0e77",
      "e6fbf3bcdf6aa7726fb3ebfc0b2bd1c41723f864f38ae3a2e6f5bdeffcf729fb21dff9f6"
      "fda85fc0690b89b227ca0751a60436dd54664449ea27f5bd90123cf7"
      "c00f05ebb8e07b92019aaa252eead94fb40f10ed38f760beb9a6ce130807fdb3535f348f"
      "8e221df78f21dc4fe8709eb8e6d46966309b1db13ce3a2182ccb5496",
      "6249f1dceaff97bff47f4ce2ff9e4bffc10ef8cf9926bce7228e74f57796654404ed91c8"
      "ce476ee3b82989e39d240e584b388e3154bb89ab739fceadb273b9db"
      "f8a9fb74e83f2d891fa49e2f897c26cb97d82e65df94bc4fd997edb3b01ff53aff2161ff"
      "ba845f36be83c4f9cd9bcfcbe51fbee0fe0ff63e11f6fd08c7e73ac8",
      "6bbd72ae03f90d2d0ffd82",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9264U, &nameCaptureInfo);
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
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/Dat_Comp_Decomp/Compression-Encoder/Neuron_Predictor/v7/"
          "codegen/neuron_predictor/fixpt/neuron_predictor_wrapper_fi"
          "xpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740318.0270949074));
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
          "Drive/Dat_Comp_Decomp/Compression-Encoder/Neuron_Predictor/v7/"
          "codegen/neuron_predictor/fixpt/fxptmp/neuron_predictor_fix"
          "pt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740318.0279398148));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("DrtTl82kLtbXTVmk34HQWC"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
