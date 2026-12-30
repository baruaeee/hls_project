#include "_coder_golomb_rice_decoder_signed_top_wrapper_fixpt_hdl_mex_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

static const mxArray *c_emlrtMexFcnResolvedFunctionsI();

static const mxArray *c_emlrtMexFcnResolvedFunctionsI()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[9]{
      "789ced5a4b4f135114be2d052158a81b83898b2e3431d1500423b8130a551e056beb231a"
      "33f4713b1d3b2f6786d2b26269e2421337ba73e94ff0a7b831e10f68"
      "58ba74dace6da7273ddc116869600eb9bd73e6dc39df79cc9c73db810456930142c80469"
      "d28f6bcd39ecf011670e924e82f280338700cf68d8918481fca333e7",
      "35d5a255abc9a85985b6ae94547dc7cad4746ada8c414d4daed042435294649a91149a76"
      "339b754e49b8442da62eaa1fc74b345f4eef28c428996d0b6537d38a"
      "c736e26f887412944382f180eb18dea763e231fd7738784c2e6ab2a6e40443ca53a140f3"
      "5a811a8229892a2d0896a60bbb4656d7ed5345a9aa5b6efb7e22f857",
      "001ec40f381e24e35be9263fd2e04dcb9054b1adbf8ae8673c41e4230017e233f954fbd4"
      "afa0b3ce3d981d7f111caf79f88cd81101f2d72b6f62c9c5ccc6e252"
      "74d9902a3436332b3c7a2a2c3753129bb92b3cd3b3f9b2f0ce10cab1cabcb02b5925616f"
      "2f56178b548d1d9dc758237f9c459dc99e561a76f1eeff498f71c0f2",
      "1126a38df9e69fd9723ff1185d143cec79f27a1f5f45f022407ebfa22f14df1aaf5285d2"
      "dabda251332b346e3e6edbf18483c3b383207cbff4fbf5a049ef4f18"
      "871b9c383039c7c40bd397d831b3e310c1f11aff0f881d11201f84fbf02cfa91e5f7a39e"
      "e2f5ab1fadafa453ba29d752f30f72b5ddcd786d35b3963b47fd681b",
      "b97e50bf97dce6e031b9979220c89a2852a3c3bef35aff874867fd670a8e9b87af881d11"
      "20ef4bfd2fda1f8aeea90d383977ba41ffead76fbf1ff414af5ffd60"
      "a3b69e98db7a5e5c11e97a22ad2537534b1bcb09bf1f40f2fbc160f78310f1fb81df0fce"
      "2f9edf0f4e47fffe78f7ebc73cea8f8e77d71f047202de1f1d8e75d7",
      "ebf5fd1176bfb0f7476340ce7856af19b5ee5fc49effef039d7aeaef915e38bf93092ebc"
      "c3d1ee78bcbc42bfb0bc7e41ea3d2faf0b81a3f507c1ba90736ec11e"
      "2fedf1cd1e53b62cea1ab7ec91556badde8811cc3dc36703f270c0f734433854875fd871"
      "10393f849c87b507e2cdb8164f00396f3fe2b58e4e021eaeaf027910",
      "f0cc07b6bfb884cc3b44222ab1c81c992532d18868f37992b58f8fe2da7e1e9cd04fdef3"
      "b2efd14f569e303f295148cefe2cd87ff5cf6952b4bdf1ee31f3f721"
      "f23c7af5f73ac7df038ebfac8bf2fced753c4e2b9efb48bcbcc613fbff03b63e0ae4309e"
      "8c5a7d1ac92faf9e43bd987e9d733da69fb70f60fd72d0f1b711fd97",
      "39f8bcf80e23fb4b3f9fbdc51f3de6fe84e9fb8ee80f0239dc7762bf479cd5be93d13fc7"
      "243f1a",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9568U, &nameCaptureInfo);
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
  emlrtSetField(
      xEntryPoints, 0, "QualifiedName",
      emlrtMxCreateString("golomb_rice_decoder_signed_top_wrapper_fixpt"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(4.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(4.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/02_GR_Decoder/01_Upack_qr_k/v7_with_zz/codegen/"
          "golomb_rice_decoder_signed_top/fixpt/golomb_rice_decoder_signed_top"
          "_wrapper_fixpt.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(740344.9707986111));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xInputs = emlrtCreateLogicalMatrix(1, 0);
  emlrtSetField(
      xEntryPoints, 1, "QualifiedName",
      emlrtMxCreateString("golomb_rice_decoder_signed_top_fixpt_logger"));
  emlrtSetField(xEntryPoints, 1, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(0.0));
  emlrtSetField(xEntryPoints, 1, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 1, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 1, "ResolvedFilePath",
      emlrtMxCreateString(
          "/MATLAB "
          "Drive/02_GR_Decoder/01_Upack_qr_k/v7_with_zz/codegen/"
          "golomb_rice_decoder_signed_top/fixpt/fxptmp/golomb_rice_decoder_sig"
          "ned_top_fixpt_logger.m"));
  emlrtSetField(xEntryPoints, 1, "TimeStamp",
                emlrtMxCreateDoubleScalar(740344.9731134259));
  emlrtSetField(xEntryPoints, 1, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 7, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("26.2.0.3468271 (R2026b) Update 2"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)c_emlrtMexFcnResolvedFunctionsI());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("6ZLPo8MSXE1zrq88zBxgVH"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  emlrtSetField(xResult, 0, "AuxData",
                emlrtMxCreateRowVectorUINT8((const uint8_T *)&v, 216U));
  return xResult;
}
