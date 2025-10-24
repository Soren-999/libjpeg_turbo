/*
 * Copyright 2020 The Chromium Authors. All Rights Reserved.
 *
 * This software is provided 'as-is', without any express or implied
 * warranty.  In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 */

#include "base/files/file.h"
#include "base/files/file_util.h"
#include "base/path_service.h"
#include "gtest-utils.h"

#include <gtest/gtest.h>
#include <string>

extern "C" int djpeg(int argc, char *argv[]);

const static std::vector<
    std::tuple<const std::string, const std::string, const std::string>>
    SCALE_IMAGE_SHA256 = {
        std::make_tuple(
            "2/1",
            "testout_420m_islow_2_1.ppm",
            "A425BBF60B7D05127749A283E7572C27719B97C1874E2DE38E94FA9559C36496"),
        std::make_tuple(
            "15/8",
            "testout_420m_islow_15_8.ppm",
            "059385050E5D07FCBB37087AEE0DAA4BB82E4BF95D22AB2F926B37F9D8686286"),
        std::make_tuple(
            "13/8",
            "testout_420m_islow_13_8.ppm",
            "4FBEE388A83CCBADDEF74970880A311B23628E977C98D45B9FB5B9D9FEDF26F4"),
        std::make_tuple(
            "11/8",
            "testout_420m_islow_11_8.ppm",
            "76702A2FA7E95D8E67CDAAA3A6258CC7493EAE6B5B787C19EDB13109CC454B40"),
        std::make_tuple(
            "9/8",
            "testout_420m_islow_9_8.ppm",
            "9C7039E4B63523A4B679E4A78B1914C1CA5B2EA1420EEB22A8E46EA53D6A6270"),
        std::make_tuple(
            "7/8",
            "testout_420m_islow_7_8.ppm",
            "B97C18C8FFE1B814E40FE94C73E38F02EFB9CEA31B247FBFE066EAD2EC0636E8"),
        std::make_tuple(
            "3/4",
            "testout_420m_islow_3_4.ppm",
            "40E304046236331040F79069958CBED430986D7457AE938DED8B2359B80B314F"),
        std::make_tuple(
            "5/8",
            "testout_420m_islow_5_8.ppm",
            "835E60CA0CCC281348F3788FF79403A46B1618E411FE287FA0B3EDCDD0835B6E"),
        std::make_tuple(
            "1/2",
            "testout_420m_islow_1_2.ppm",
            "65D762BF59613A0AF695ACE2AB80ECD75D21D8204DF58BC7FC6E8B7263157B86"),
        std::make_tuple(
            "3/8",
            "testout_420m_islow_3_8.ppm",
            "23AE0875F4F42BFD60811779072F7A9DDEBD60FF234415E710DDCD2D8C2C98D4"),
        std::make_tuple(
            "1/4",
            "testout_420m_islow_1_4.ppm",
            "14E6107513F8B807E3A01A1C67659BBEDD1B8B75C2FD3BF1BFB9BA427292C7D4"),
        std::make_tuple("1/8",
                        "testout_420m_islow_1_8.ppm",
                        "720C645C02E13EE4DEB0D9E7D25651FE0F21F7A89804D18D48BB51"
                        "E1C9F85E0F")};

class DJPEGTestScalingDCT : public
  ::testing::TestWithParam<std::tuple<const std::string,
                                      const std::string,
                                      const std::string>> {};

TEST_P(DJPEGTestScalingDCT, Test) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII(std::get<1>(GetParam()));

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-scale";
  std::string arg4 = std::get<0>(GetParam());
  std::string arg5 = "-nosmooth";
  std::string arg6 = "-ppm";
  std::string arg7 = "-outfile";
  std::string arg8 = output_path.MaybeAsASCII();
  std::string arg9 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(10, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  EXPECT_TRUE(CompareFileAndSha256(output_path, std::get<2>(GetParam())));
}

INSTANTIATE_TEST_SUITE_P(TestScalingDCT,
                         DJPEGTestScalingDCT,
                         ::testing::ValuesIn(SCALE_IMAGE_SHA256));

TEST(DJPEGTest, ISlow420256) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_islow_256.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-colors";
  std::string arg4 = "256";
  std::string arg5 = "-bmp";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "F266B4F308755E2FDA09A8ED13D20B8EE32406057F66EBC3B5A5C49F9BCDE883";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow420565) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_islow_565.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb565";
  std::string arg4 = "-dither";
  std::string arg5 = "none";
  std::string arg6 = "-bmp";
  std::string arg7 = "-outfile";
  std::string arg8 = output_path.MaybeAsASCII();
  std::string arg9 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(10, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "CE9922B1AA2AE4E2FBD24B990B9DDD4DD9EF7236D4FA281B65E0AE007BECAE0A";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow420565D) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_islow_565D.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb565";
  std::string arg4 = "-bmp";
  std::string arg5 = "-outfile";
  std::string arg6 = output_path.MaybeAsASCII();
  std::string arg7 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(8, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "E36187313B6F4880D2CE116DF4BFBFBCC15E3264F890B2F7603476E5923DCE0A";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow420M565) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420m_islow_565.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-nosmooth";
  std::string arg4 = "-rgb565";
  std::string arg5 = "-dither";
  std::string arg6 = "none";
  std::string arg7 = "-bmp";
  std::string arg8 = "-outfile";
  std::string arg9 = output_path.MaybeAsASCII();
  std::string arg10 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0], &arg10[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(11, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "C8710D8CB820FFDAEF9020191A8CD6A771D1AD90E3C28DFD59E8D6D4CB578AC9";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow420M565D) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420m_islow_565D.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-nosmooth";
  std::string arg4 = "-rgb565";
  std::string arg5 = "-bmp";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "97FBCB0D071824C806C2BF4A36687045ED6FAE2774125EF3F9DAA9D77D5B8BC7";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow420Skip1531) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_islow_skip15_31.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-skip";
  std::string arg4 = "15,31";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "958A9AB2AA7E54381AD78E7576300ED7073FD8A3D0CF24D24FDEFD4A18D8D3DA";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

#ifdef C_ARITH_CODING_SUPPORTED
TEST(DJPEGTest, ISlow420AriSkip16139) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testimgari.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII(
                              "testout_420_islow_ari_skip16_139.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-skip";
  std::string arg4 = "16,139";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "3DB70411E66A7B7B9ADB0DA061B4AA884A4A212622D69CEB5DB371D591883AEE";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow420AriCrop53x5344) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testimgari.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII(
                              "testout_420_islow_ari_crop53x53_4_4.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-crop";
  std::string arg4 = "53x53+4+4";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "BBE435284000449F63F75B0AD5DBD0DDCD74BF4449EEB0E6727AF0393E487063";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFast420MAri) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testimgari.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420m_ifast_ari.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-fast";
  std::string arg2 = "-ppm";
  std::string arg3 = "-outfile";
  std::string arg4 = output_path.MaybeAsASCII();
  std::string arg5 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(6, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "4E22CB51AFDB14744FAE360548C69D1879191FBEA72880BCB43F453D25090EEA";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow444AriCrop37x3700) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_444_islow_ari.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII(
                              "testout_444_islow_ari_crop37x37_0_0.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-crop";
  std::string arg4 = "37x37+0+0";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "2908108B4D3E100B31CEACFA8FD0BA37FBCFA6D092C6F0BA3FD42C0CEFD490BA";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}
#endif

TEST(DJPEGTest, RGBISlow) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_rgb_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_rgb_islow.ppm");
  base::FilePath output_icc_path(GetTargetDirectory());
  output_icc_path = output_icc_path.AppendASCII("testout_rgb_islow.icc");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-ppm";
  std::string arg4 = "-icc";
  std::string arg5 = output_icc_path.MaybeAsASCII();
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "FB784AA5A42950D91352251515F8B3E3755A32E4C51E92864EFB90022ED63785";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
  const std::string ICC_EXPECTED_SHA256 =
      "1A996EBE6B5D1E7A21620993CE1903DF16E4E8FA6CCA312BEDFB5AE133E62B4D";
  EXPECT_TRUE(CompareFileAndSha256(output_icc_path, ICC_EXPECTED_SHA256));
}

TEST(DJPEGTest, RGBISlow565) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_rgb_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_rgb_islow_565.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb565";
  std::string arg4 = "-dither";
  std::string arg5 = "none";
  std::string arg6 = "-bmp";
  std::string arg7 = "-outfile";
  std::string arg8 = output_path.MaybeAsASCII();
  std::string arg9 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(10, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "4EDE308D17B0A73495FBD211D931D227D36848C9DC8FC5395C0E65DB96611D94";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, RGBISlow565D) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_rgb_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_rgb_islow_565D.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb565";
  std::string arg4 = "-bmp";
  std::string arg5 = "-outfile";
  std::string arg6 = output_path.MaybeAsASCII();
  std::string arg7 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(8, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "5AE66BDDDE5A2C15FBFC67EC095D44406C9E1FC30F108DF341CB9353C64D1B65";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFast422) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_422_ifast_opt.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_422_ifast.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "fast";
  std::string arg3 = "-outfile";
  std::string arg4 = output_path.MaybeAsASCII();
  std::string arg5 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(6, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "D8383E8C8C2C60A4B46A27CF44CEC2F33E53AC377382CA146E6B65F6473698B9";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFast422M) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_422_ifast_opt.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_422m_ifast.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "fast";
  std::string arg3 = "-nosmooth";
  std::string arg4 = "-outfile";
  std::string arg5 = output_path.MaybeAsASCII();
  std::string arg6 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(7, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "FD0B7BA708AB37309BA34F9BE2E2609B1FF3230668115FF15F7374B5EDAFA1E4";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFast422M565) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_422_ifast_opt.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_422m_ifast_565.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-nosmooth";
  std::string arg4 = "-rgb565";
  std::string arg5 = "-dither";
  std::string arg6 = "none";
  std::string arg7 = "-bmp";
  std::string arg8 = "-outfile";
  std::string arg9 = output_path.MaybeAsASCII();
  std::string arg10 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0], &arg10[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(11, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "1F723634E1DD7A384F530DFA2AD7540890C0938C9204780477185965B0D8678C";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFast422M565D) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_422_ifast_opt.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_422m_ifast_565D.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-nosmooth";
  std::string arg4 = "-rgb565";
  std::string arg5 = "-bmp";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "E5B36812B0B3632D896033C32FA6B8C027C3B6BC94B89865161ED30EF29B812C";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFastProg420Q100) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_420_q100_ifast_prog.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_q100_ifast.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "fast";
  std::string arg3 = "-outfile";
  std::string arg4 = output_path.MaybeAsASCII();
  std::string arg5 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(6, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "C83E11B414387AC9D7607D58DC656B452098B1A2DAAF3F5B4CC1A16D12DBFC9A";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFastProg420MQ100) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_420_q100_ifast_prog.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420m_q100_ifast.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "fast";
  std::string arg3 = "-nosmooth";
  std::string arg4 = "-outfile";
  std::string arg5 = output_path.MaybeAsASCII();
  std::string arg6 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(7, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "743A6B5AB88D2988E8B3C96F6765DDCE7E8623434B1C122D7DF90843E9DB40A7";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, GrayISlow) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_gray_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_gray_islow.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-outfile";
  std::string arg4 = output_path.MaybeAsASCII();
  std::string arg5 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(6, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "AC5CF239FCDB60CD11128EAC249AD5D4641772D4E5D61EFF1950B45A533BE25F";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, GrayISlowRGB) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_gray_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_gray_islow_rgb.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb";
  std::string arg4 = "-outfile";
  std::string arg5 = output_path.MaybeAsASCII();
  std::string arg6 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(7, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "352F17A8CAA5B50A95DA0168740A91BCA2347A34F37391BDEBA5559CC6F1F228";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, GrayISlow565) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_gray_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_gray_islow_565.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb565";
  std::string arg4 = "-dither";
  std::string arg5 = "none";
  std::string arg6 = "-bmp";
  std::string arg7 = "-outfile";
  std::string arg8 = output_path.MaybeAsASCII();
  std::string arg9 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(10, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "AB9F48EAB482293A174CF1FA440AB771D232FF03853784CAE16FC7C0D702EC68";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, GrayISlow565D) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_gray_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_gray_islow_565D.bmp");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-rgb565";
  std::string arg4 = "-bmp";
  std::string arg5 = "-outfile";
  std::string arg6 = output_path.MaybeAsASCII();
  std::string arg7 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(8, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "FEADEC7CBA158FA4BA36238E6AF7CF018B37F612FDFAAE49C8778A950EAE4EFE";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, FloatProg3x2) {

  base::FilePath input_image_path;
#if defined(WITH_SIMD) && (defined(__i386__) || defined(__x86_64__))
  GetTestFilePath(&input_image_path, "testout_3x2_float_prog_sse.jpg");
#else
  GetTestFilePath(&input_image_path, "testout_3x2_float_prog.jpg");
#endif
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_3x2_float.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "float";
  std::string arg3 = "-outfile";
  std::string arg4 = output_path.MaybeAsASCII();
  std::string arg5 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(6, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
#if defined(WITH_SIMD) && (defined(__i386__) || defined(__x86_64__))
  const std::string EXPECTED_SHA256 =
      "426B0F93EF3EAB9453B1D64041F59517EA0107853F461527623DBB241EAE9659";
#else
  const std::string EXPECTED_SHA256 =
      "4257045F1305852122DB2FD00EC2F87571F7535180D2588997BA8099008190A3";
#endif
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, IFastProg3x2) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_3x2_ifast_prog.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_3x2_ifast.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "fast";
  std::string arg3 = "-outfile";
  std::string arg4 = output_path.MaybeAsASCII();
  std::string arg5 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(6, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "E97378D7B6488096429B0E797D6E8EF4118D17D60051477F11ACD9B23EB9F40D";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlowProgCrop62x627171) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_420_islow_prog.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII(
                              "testout_420_islow_prog_crop62x62_71_71.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-crop";
  std::string arg4 = "62x62+71+71";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "1E1D81CFEF9A081858F0792B24C0248F0F7354E1FD83A11638EEF11433C34776";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlow444Skip16) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_444_islow.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_444_islow_skip1_6.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-skip";
  std::string arg4 = "1,6";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "D0780A4B93B0F04237C5E1EEF6FBD6B43173BFAD541866C70AB0F4E762451F74";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(DJPEGTest, ISlowProg444Crop98x981313) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testout_444_islow_prog.jpg");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII(
                              "testout_444_islow_prog_crop98x98_13_13.ppm");

  std::string prog_name = "djpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-crop";
  std::string arg4 = "98x98+13+13";
  std::string arg5 = "-ppm";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(djpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "0BD89D6671879B1E884AB3FD8321B9295F3D09415D9B1629C12B0808BA5A7728";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}
