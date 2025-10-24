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

extern "C" int tjbench(int argc, char *argv[]);

// Test image files and their expected SHA-256 sums.
const static std::vector<std::pair<const std::string,
                                   const std::string>> IMAGE_SHA256_BASELINE = {
  { "testout_tile_GRAY_Q95_8x8.ppm",
    "94632D15BE39F1279906FD0AD5FC469153AAC255A214D33F92DDE73CE62A5E68" },
  { "testout_tile_420_Q95_8x8.ppm",
    "606BECEA1D43C833437B5DF66C6972784E88BEF462B222580A175C5471F85752" },
  { "testout_tile_422_Q95_8x8.ppm",
    "AE6178AD46B937EA4BE90D02C629E1B2832D0860DF6E3B79965B1E898DC0770A" },
  { "testout_tile_444_Q95_8x8.ppm",
    "7397EEBA1852F3FE58D736C5FC4F24178544DA08E417EE3561649DE6CB642384" },
  { "testout_tile_GRAY_Q95_16x16.ppm",
    "94632D15BE39F1279906FD0AD5FC469153AAC255A214D33F92DDE73CE62A5E68" },
  { "testout_tile_420_Q95_16x16.ppm",
    "CD62A96744FF3D0F23650C4DD144CC507FE133F253EE0E972ED7CD43DB5D1215" },
  { "testout_tile_422_Q95_16x16.ppm",
    "FAD3F3222925FA9636F3EF5D54DE4A0AD37D878F364FC21D81C08FD9A9ED44BF" },
  { "testout_tile_444_Q95_16x16.ppm",
    "7397EEBA1852F3FE58D736C5FC4F24178544DA08E417EE3561649DE6CB642384" },
  { "testout_tile_GRAY_Q95_32x32.ppm",
    "94632D15BE39F1279906FD0AD5FC469153AAC255A214D33F92DDE73CE62A5E68" },
  { "testout_tile_420_Q95_32x32.ppm",
    "663890543B9B867DB9F67EE1CCFD4E4052C6AD5F49E5AF9696FAF304E25EC62D" },
  { "testout_tile_422_Q95_32x32.ppm",
    "3EA7C44CADE1686A9C7C2A975780D15147E3A5CE1ED2C412D645E41AE2C8BFFF" },
  { "testout_tile_444_Q95_32x32.ppm",
    "7397EEBA1852F3FE58D736C5FC4F24178544DA08E417EE3561649DE6CB642384" },
  { "testout_tile_GRAY_Q95_64x64.ppm",
    "94632D15BE39F1279906FD0AD5FC469153AAC255A214D33F92DDE73CE62A5E68" },
  { "testout_tile_420_Q95_64x64.ppm",
    "3902B8478E57048062E2E96CB2C91A235CB6EA3D90485604121ECFB710525F90" },
  { "testout_tile_422_Q95_64x64.ppm",
    "D02D02B60262FA5BBD48C34F12672D6CA17E3971527C2D4E3C9F4DA217DA5E7D" },
  { "testout_tile_444_Q95_64x64.ppm",
    "7397EEBA1852F3FE58D736C5FC4F24178544DA08E417EE3561649DE6CB642384" },
  { "testout_tile_GRAY_Q95_128x128.ppm",
    "94632D15BE39F1279906FD0AD5FC469153AAC255A214D33F92DDE73CE62A5E68" },
  { "testout_tile_420_Q95_128x128.ppm",
    "2ACF107DE52D18B8F04E077D3D21908A0F52B4E7AA617952A65D083DD112465A" },
  { "testout_tile_422_Q95_128x128.ppm",
    "D783048F29F3E275A3271BA2EE1C6E5C18A937204D203032EFD6EC1AEA281D01" },
  { "testout_tile_444_Q95_128x128.ppm",
    "7397EEBA1852F3FE58D736C5FC4F24178544DA08E417EE3561649DE6CB642384" },
};

class TJBenchTest : public
  ::testing::TestWithParam<std::pair<const std::string, const std::string>> {

 protected:

  static void SetUpTestSuite() {
    base::FilePath resource_path;
    ASSERT_TRUE(base::PathService::Get(base::DIR_SRC_TEST_DATA_ROOT, &resource_path));
    resource_path = resource_path.AppendASCII("third_party");
    resource_path = resource_path.AppendASCII("libjpeg_turbo");
    resource_path = resource_path.AppendASCII("testimages");
    resource_path = resource_path.AppendASCII("testorig.ppm");
    ASSERT_TRUE(base::PathExists(resource_path));

    base::FilePath target_path(GetTargetDirectory());
    target_path = target_path.AppendASCII("testout_tile.ppm");

    ASSERT_TRUE(base::CopyFile(resource_path, target_path));

    std::string prog_name = "tjbench";
    std::string arg1 = target_path.MaybeAsASCII();
    std::string arg2 = "95";
    std::string arg3 = "-rgb";
    std::string arg4 = "-quiet";
    std::string arg5 = "-tile";
    std::string arg6 = "-benchtime";
    std::string arg7 = "0.01";
    std::string arg8 = "-warmup";
    std::string arg9 = "0";
    char *command_line[] = { &prog_name[0],
                             &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                             &arg6[0], &arg7[0], &arg8[0], &arg9[0],
                           };
    // Generate test image tiles.
    EXPECT_EQ(tjbench(10, command_line), 0);
  }

};

TEST_P(TJBenchTest, TestTileBaseline) {
  // Construct path for test image file.
  base::FilePath test_image_path(GetTargetDirectory());
  test_image_path = test_image_path.AppendASCII(std::get<0>(GetParam()));

  // Compare expected SHA-256 sum against that of test image.
  EXPECT_TRUE(CompareFileAndSha256(test_image_path, std::get<1>(GetParam())));
}

INSTANTIATE_TEST_SUITE_P(TestTileBaseline,
                         TJBenchTest,
                         ::testing::ValuesIn(IMAGE_SHA256_BASELINE));

// Test image files and their expected SHA-256 sums.
const static std::vector<std::pair<const std::string,
                                   const std::string>> IMAGE_SHA256_MERGED = {
  { "testout_tilem_420_Q95_8x8.ppm",
    "8BA4215D2F8A067A8D16AD12B8A514242DDFEB6ADCE898FFDAD44BAF965D13B2" },
  { "testout_tilem_422_Q95_8x8.ppm",
    "DFB68CA806FBCE3043A85805318BC5EC60F40739A21D3A38326DF00E8B7CDAA5" },
  { "testout_tilem_420_Q95_16x16.ppm",
    "D196CE16600CB103C6D8D4A8BE6B184EAB96604285F32FECCC86AC0DF5FEA689" },
  { "testout_tilem_422_Q95_16x16.ppm",
    "8787297288EFD9956A5379C72E52E8BD76E67DCA1FDB308C62B76DFF4C7D8CFF" },
  { "testout_tilem_420_Q95_32x32.ppm",
    "D196CE16600CB103C6D8D4A8BE6B184EAB96604285F32FECCC86AC0DF5FEA689" },
  { "testout_tilem_422_Q95_32x32.ppm",
    "8787297288EFD9956A5379C72E52E8BD76E67DCA1FDB308C62B76DFF4C7D8CFF" },
  { "testout_tilem_420_Q95_64x64.ppm",
    "D196CE16600CB103C6D8D4A8BE6B184EAB96604285F32FECCC86AC0DF5FEA689" },
  { "testout_tilem_422_Q95_64x64.ppm",
    "8787297288EFD9956A5379C72E52E8BD76E67DCA1FDB308C62B76DFF4C7D8CFF" },
  { "testout_tilem_420_Q95_128x128.ppm",
    "D196CE16600CB103C6D8D4A8BE6B184EAB96604285F32FECCC86AC0DF5FEA689" },
  { "testout_tilem_422_Q95_128x128.ppm",
    "8787297288EFD9956A5379C72E52E8BD76E67DCA1FDB308C62B76DFF4C7D8CFF" },
};

class TJBenchTestMerged : public
  ::testing::TestWithParam<std::pair<const std::string, const std::string>> {

 protected:

  static void SetUpTestSuite() {
    base::FilePath resource_path;
    ASSERT_TRUE(base::PathService::Get(base::DIR_SRC_TEST_DATA_ROOT, &resource_path));
    resource_path = resource_path.AppendASCII("third_party");
    resource_path = resource_path.AppendASCII("libjpeg_turbo");
    resource_path = resource_path.AppendASCII("testimages");
    resource_path = resource_path.AppendASCII("testorig.ppm");
    ASSERT_TRUE(base::PathExists(resource_path));

    base::FilePath target_path(GetTargetDirectory());
    target_path = target_path.AppendASCII("testout_tilem.ppm");

    ASSERT_TRUE(base::CopyFile(resource_path, target_path));

    std::string prog_name = "tjbench";
    std::string arg1 = target_path.MaybeAsASCII();
    std::string arg2 = "95";
    std::string arg3 = "-rgb";
    std::string arg4 = "-fastupsample";
    std::string arg5 = "-quiet";
    std::string arg6 = "-tile";
    std::string arg7 = "-benchtime";
    std::string arg8 = "0.01";
    std::string arg9 = "-warmup";
    std::string arg10 = "0";
    char *command_line[] = { &prog_name[0],
                             &arg1[0], &arg2[0], &arg3[0], &arg4[0], &arg5[0],
                             &arg6[0], &arg7[0], &arg8[0], &arg9[0], &arg10[0]
                           };
    // Generate test image output tiles.
    EXPECT_EQ(tjbench(11, command_line), 0);
  }

};

TEST_P(TJBenchTestMerged, TestTileMerged) {
  // Construct path for test image file.
  base::FilePath test_image_path(GetTargetDirectory());
  test_image_path = test_image_path.AppendASCII(std::get<0>(GetParam()));

  // Compare expected SHA-256 sum against that of test image.
  EXPECT_TRUE(CompareFileAndSha256(test_image_path, std::get<1>(GetParam())));
}

INSTANTIATE_TEST_SUITE_P(TestTileMerged,
                         TJBenchTestMerged,
                         ::testing::ValuesIn(IMAGE_SHA256_MERGED));
