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

extern "C" int cjpeg(int argc, char *argv[]);

TEST(CJPEGTest, RGBISlow) {

  base::FilePath icc_path;
  GetTestFilePath(&icc_path, "test1.icc");
  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_rgb_islow.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-rgb";
  std::string arg2 = "-dct";
  std::string arg3 = "int";
  std::string arg4 = "-icc";
  std::string arg5 = icc_path.MaybeAsASCII();
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0],
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "D6B302F95892D620214885CD7B8BC53FE3BDD277F577793CA5799DEB50CE8C64";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, IFastOpt422) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_422_ifast_opt.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-sample";
  std::string arg2 = "2x1";
  std::string arg3 = "-dct";
  std::string arg4 = "fast";
  std::string arg5 = "-opt";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0],
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "CA5432F594CFA4477525842929641DA0C67161AC9A276B82CAB233FF79026CC5";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, IFastProg420Q100) {

  base::FilePath scans_path;
  GetTestFilePath(&scans_path, "test.scan");
  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_q100_ifast_prog.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-sample";
  std::string arg2 = "2x2";
  std::string arg3 = "-quality";
  std::string arg4 = "100";
  std::string arg5 = "-dct";
  std::string arg6 = "fast";
  std::string arg7 = "-scans";
  std::string arg8 = scans_path.MaybeAsASCII();
  std::string arg9 = "-outfile";
  std::string arg10 = output_path.MaybeAsASCII();
  std::string arg11 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0], &arg10[0],
                           &arg11[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(12, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "2E1C96984C2B65CD24ED54AB01AA1245F1A68DB3D6DDFB0E1A0EEB052A9E226E";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, GrayISlow) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_gray_islow.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-gray";
  std::string arg2 = "-dct";
  std::string arg3 = "int";
  std::string arg4 = "-outfile";
  std::string arg5 = output_path.MaybeAsASCII();
  std::string arg6 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0],
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(7, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "B39BA716128C02501DB3E461D025D76225F7B68710E41227FEAD5389A3E2288F";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, IFastOpt420S) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420s_ifast_opt.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-sample";
  std::string arg2 = "2x2";
  std::string arg3 = "-smooth";
  std::string arg4 = "1";
  std::string arg5 = "-dct";
  std::string arg6 = "int";
  std::string arg7 = "-opt";
  std::string arg8 = "-outfile";
  std::string arg9 = output_path.MaybeAsASCII();
  std::string arg10 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0], &arg10[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(11, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "052AA45F4184F290BE8C58EA24F679DAE5364670E9FF0B88314537E45F984C0A";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, FloatProg3x2) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_3x2_float_prog.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-sample";
  std::string arg2 = "3x2";
  std::string arg3 = "-dct";
  std::string arg4 = "float";
  std::string arg5 = "-prog";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
#if defined(WITH_SIMD) && (defined(__i386__) || defined(__x86_64__))
  const std::string EXPECTED_SHA256 =
      "E5B4D96635EA98AD4F83231A657AD964F7B22FF7B140E6C9BF4BBF443D97A65A";
#else
  const std::string EXPECTED_SHA256 =
      "D63416D77A7B07DA9B78B619E23181D0CFCAEEBBB40956B3EDE36CB557AE651A";
#endif
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, IFastProg3x2) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_3x2_ifast_prog.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-sample";
  std::string arg2 = "3x2";
  std::string arg3 = "-dct";
  std::string arg4 = "fast";
  std::string arg5 = "-prog";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "AFF4EFB205FA7CD2A9A8FD186ED8E50A773FB97DE379E67564358B5BECCF7666";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

#ifdef C_ARITH_CODING_SUPPORTED
TEST(CJPEGTest, ISlowAri420) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_islow_ari.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-arithmetic";
  std::string arg4 = "-outfile";
  std::string arg5 = output_path.MaybeAsASCII();
  std::string arg6 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(7, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "4672C7F08864CD0A8C73A4FA4B66CA32B635D38464551C1ECF06564AE8C89B38";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, ISlowProgAri444) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_444_islow_progari.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-sample";
  std::string arg2 = "1x1";
  std::string arg3 = "-dct";
  std::string arg4 = "int";
  std::string arg5 = "-prog";
  std::string arg6 = "-arithmetic";
  std::string arg7 = "-outfile";
  std::string arg8 = output_path.MaybeAsASCII();
  std::string arg9 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0], &arg9[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(10, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "321926BB8252F9CEB7B9304039E2488A3309D2AB0DAFBBABB8FE5A7F3CB9ADF2";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, ISlowAri444) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_444_islow_ari.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-arithmetic";
  std::string arg4 = "-sample";
  std::string arg5 = "1x1";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "51AEC3D6167EC77C67B5ABE99E2EDEE96CDDD532BAB5F5617D8E01BB80787904";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}
#endif

TEST(CJPEGTest, ISlowProg420) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_420_islow_prog.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-prog";
  std::string arg4 = "-outfile";
  std::string arg5 = output_path.MaybeAsASCII();
  std::string arg6 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(7, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "5218F80DEF34C0740EA4AA3625AC9320AA3B47BBC9C4E40801CB049325D0C67B";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, ISlow444) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_444_islow.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-sample";
  std::string arg4 = "1x1";
  std::string arg5 = "-outfile";
  std::string arg6 = output_path.MaybeAsASCII();
  std::string arg7 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(8, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "C07BD7A4D003F922F008080BDE6F7F0DFEABF797CFFD879102E9FA52D397CE24";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}

TEST(CJPEGTest, ISlowProg444) {

  base::FilePath input_image_path;
  GetTestFilePath(&input_image_path, "testorig.ppm");
  base::FilePath output_path(GetTargetDirectory());
  output_path = output_path.AppendASCII("testout_444_islow_prog.jpg");

  std::string prog_name = "cjpeg";
  std::string arg1 = "-dct";
  std::string arg2 = "int";
  std::string arg3 = "-prog";
  std::string arg4 = "-sample";
  std::string arg5 = "1x1";
  std::string arg6 = "-outfile";
  std::string arg7 = output_path.MaybeAsASCII();
  std::string arg8 = input_image_path.MaybeAsASCII();

  char *command_line[] = { &prog_name[0],
                           &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                           &arg6[0], &arg7[0], &arg8[0]
                         };
  // Generate test image file.
  EXPECT_EQ(cjpeg(9, command_line), 0);

  // Compare expected SHA-256 sum against that of test image.
  const std::string EXPECTED_SHA256 =
      "C5EF93C89C7B22A0972170188B588AFB0DBB9660EFDBE1F1536AC1C7601D3967";
  EXPECT_TRUE(CompareFileAndSha256(output_path, EXPECTED_SHA256));
}
