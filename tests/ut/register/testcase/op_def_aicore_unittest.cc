/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include <gtest/gtest.h>
#include <vector>
#include <string>
#include "register/op_def_registry.h"
#include "base/asc/opdef/op_def_impl.h"

namespace ops {

namespace {

class OpDefAICoreUT : public testing::Test {
 protected:
  void SetUp() {}
  void TearDown() {}
};

ge::graphStatus TestGenSimplifiedKey(gert::TilingContext *context, ge::char_t *simplified_key) {
  (void)context;
  (void)simplified_key;
  return ge::GRAPH_SUCCESS;
}

TEST_F(OpDefAICoreUT, GenSimplifiedKeyTest) {
  OpAICoreDef aicore_def;
  EXPECT_EQ(aicore_def.GetGenSimplifiedKey(), nullptr);
  EXPECT_EQ(&aicore_def.SetGenSimplifiedKey(TestGenSimplifiedKey), &aicore_def);
  EXPECT_EQ(aicore_def.GetGenSimplifiedKey(), &TestGenSimplifiedKey);

  OpAICoreDef copied(aicore_def);
  EXPECT_EQ(copied.GetGenSimplifiedKey(), &TestGenSimplifiedKey);

  OpAICoreDef assigned;
  assigned = aicore_def;
  EXPECT_EQ(assigned.GetGenSimplifiedKey(), &TestGenSimplifiedKey);
}

TEST_F(OpDefAICoreUT, AICoreTest) {
  OpAICoreDef aicoreDef;
  OpAICoreConfig config;
  config.DynamicCompileStaticFlag(true)
      .DynamicFormatFlag(true)
      .DynamicRankSupportFlag(true)
      .DynamicShapeSupportFlag(true)
      .NeedCheckSupportFlag(true)
      .PrecisionReduceFlag(true);
  std::map<ge::AscendString, ge::AscendString> cfgs = config.GetCfgInfo();
  EXPECT_EQ(cfgs["dynamicCompileStatic.flag"], "true");
  EXPECT_EQ(cfgs["dynamicFormat.flag"], "true");
  EXPECT_EQ(cfgs["dynamicRankSupport.flag"], "true");
  EXPECT_EQ(cfgs["dynamicShapeSupport.flag"], "true");
  EXPECT_EQ(cfgs["needCheckSupport.flag"], "true");
  EXPECT_EQ(cfgs["precision_reduce.flag"], "true");
  config.DynamicCompileStaticFlag(false)
      .DynamicFormatFlag(false)
      .DynamicRankSupportFlag(false)
      .DynamicShapeSupportFlag(false)
      .NeedCheckSupportFlag(false)
      .PrecisionReduceFlag(false);
  cfgs = config.GetCfgInfo();
  EXPECT_EQ(cfgs["dynamicCompileStatic.flag"], "false");
  EXPECT_EQ(cfgs["dynamicFormat.flag"], "false");
  EXPECT_EQ(cfgs["dynamicRankSupport.flag"], "false");
  EXPECT_EQ(cfgs["dynamicShapeSupport.flag"], "false");
  EXPECT_EQ(cfgs["needCheckSupport.flag"], "false");
  EXPECT_EQ(cfgs["precision_reduce.flag"], "false");
  aicoreDef.AddConfig("ascend310p", config);
  aicoreDef.AddConfig("ascend910", config);
  aicoreDef.AddConfig("ascend310p", config);
  std::map<ge::AscendString, OpAICoreConfig> aicfgs = aicoreDef.GetAICoreConfigs();
  EXPECT_TRUE(aicfgs.find("ascend310p") != aicfgs.end());
  EXPECT_EQ(aicfgs.size(), 2);
  aicoreDef.AddConfig("ascend310p");
  aicfgs = aicoreDef.GetAICoreConfigs();
  config = aicfgs["ascend310p"];
  cfgs = config.GetCfgInfo();
  EXPECT_EQ(cfgs["dynamicCompileStatic.flag"], "true");
  EXPECT_EQ(cfgs["dynamicFormat.flag"], "true");
  EXPECT_EQ(cfgs["dynamicRankSupport.flag"], "true");
  EXPECT_EQ(cfgs["dynamicShapeSupport.flag"], "true");
  EXPECT_EQ(cfgs["needCheckSupport.flag"], "false");
  EXPECT_EQ(cfgs["precision_reduce.flag"], "true");

  // test ZeroEleOutputLaunch
  aicoreDef.LaunchWithZeroEleOutputTensors(true);
  EXPECT_EQ(aicoreDef.GetZeroEleOutputLaunchFlag(), true);
  // test default aicore config
  OpAICoreConfig configDefault("ascend310p");
  cfgs = configDefault.GetCfgInfo();
  EXPECT_EQ(cfgs["dynamicCompileStatic.flag"], "true");
  EXPECT_EQ(cfgs["dynamicFormat.flag"], "true");
  EXPECT_EQ(cfgs["dynamicRankSupport.flag"], "true");
  EXPECT_EQ(cfgs["dynamicShapeSupport.flag"], "true");
  EXPECT_EQ(cfgs["needCheckSupport.flag"], "false");
  EXPECT_EQ(cfgs["precision_reduce.flag"], "true");

  OpAICPUDef aicpuDef;
  aicpuDef.ExtendCfgInfo("opInfo.opsFlag", "OPS_FLAG_OPEN");
  auto &cfgInfo = aicpuDef.GetCfgInfo();
  EXPECT_EQ(cfgInfo["opInfo.opsFlag"], "OPS_FLAG_OPEN");

  OpHostCPUDef opHostCPUDef;
  opHostCPUDef.ExtendCfgInfo("opInfo.opsFlagHost", "OPS_FLAG_OPEN");
  auto &cfgInfoHost = opHostCPUDef.GetCfgInfo();
  EXPECT_EQ(cfgInfoHost["opInfo.opsFlagHost"], "OPS_FLAG_OPEN");
}

template <typename T>
class OpCpuDefUT : public testing::Test {};

using CpuDefTypes = testing::Types<OpAICPUDef, OpHostCPUDef>;
TYPED_TEST_SUITE(OpCpuDefUT, CpuDefTypes);

TYPED_TEST(OpCpuDefUT, CopyAndAssignmentPreserveIndependentConfiguration) {
  TypeParam source;
  source.ExtendCfgInfo("test.key", "original");
  TypeParam copy(source);
  TypeParam assigned;
  assigned = source;
  source.ExtendCfgInfo("test.key", "changed");
  EXPECT_EQ(copy.GetConfigValue("test.key"), "original");
  EXPECT_EQ(assigned.GetConfigValue("test.key"), "original");
  EXPECT_EQ(copy.GetCfgKeys(), assigned.GetCfgKeys());
  EXPECT_EQ(copy.GetCfgInfo(), assigned.GetCfgInfo());
  assigned = assigned;
  EXPECT_EQ(assigned.GetConfigValue("test.key"), "original");
}

TYPED_TEST(OpCpuDefUT, NullImplementationDoesNotDereferenceOrOverwriteConfiguration) {
  TypeParam invalid;
  invalid.impl_.reset();
  EXPECT_EQ(&invalid.ExtendCfgInfo("test.key", "ignored"), &invalid);
  EXPECT_TRUE(invalid.GetCfgKeys().empty());
  EXPECT_TRUE(invalid.GetCfgInfo().empty());
  EXPECT_STREQ(invalid.GetConfigValue("test.key").GetString(), "");

  TypeParam copy(invalid);
  EXPECT_TRUE(copy.GetCfgKeys().empty());
  EXPECT_TRUE(copy.GetCfgInfo().empty());

  TypeParam valid;
  valid.ExtendCfgInfo("test.key", "preserved");
  valid = invalid;
  EXPECT_EQ(valid.GetConfigValue("test.key"), "preserved");
  invalid = valid;
  EXPECT_EQ(invalid.impl_, nullptr);
  invalid = invalid;
  EXPECT_EQ(invalid.impl_, nullptr);
}

TEST_F(OpDefAICoreUT, CopyCtorCopiesZeroEleOutputLaunchFlag) {
  OpAICoreDef aicoreDef;
  aicoreDef.LaunchWithZeroEleOutputTensors(true);
  EXPECT_EQ(aicoreDef.GetZeroEleOutputLaunchFlag(), true);

  OpAICoreDef copiedAicoreDef(aicoreDef);
  EXPECT_EQ(copiedAicoreDef.GetZeroEleOutputLaunchFlag(), true);
}

}  // namespace
}  // namespace ops
