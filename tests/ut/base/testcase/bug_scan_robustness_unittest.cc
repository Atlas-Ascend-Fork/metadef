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
#include <cstdint>
#include <cwchar>
#include <string>
#include <vector>

#include "common/checker.h"
#include "common/ge_common/string_util.h"
#include "graph/any_value.h"
#include "exe_graph/runtime/op_execute_prepare_context.h"
#include "exe_graph/runtime/storage_shape.h"
#include "base/context_builder/op_kernel_run_context_builder.h"

namespace ge {
namespace {
class BugScanRobustnessUT : public testing::Test {};

// ctype functions must receive unsigned char representable values even for UTF-8 high bytes
TEST_F(BugScanRobustnessUT, TrimUtf8StringKeepsNonAsciiBytes) {
  std::string s = "  \xE4\xB8\xAD\xE6\x96\x87\t";
  EXPECT_EQ(StringUtils::Trim(s), "\xE4\xB8\xAD\xE6\x96\x87");
  std::string leading = "  \xE4\xB8\xAD";
  EXPECT_EQ(StringUtils::Ltrim(leading), "\xE4\xB8\xAD");
  std::string trailing = "\xE4\xB8\xAD  ";
  EXPECT_EQ(StringUtils::Rtrim(trailing), "\xE4\xB8\xAD");
}

TEST_F(BugScanRobustnessUT, IsSignedInt32RejectsHighByteString) {
  EXPECT_TRUE(StringUtils::IsSignedInt32("-123"));
  // stoi parses the leading "1" successfully, the high bytes must be rejected by isdigit
  EXPECT_FALSE(StringUtils::IsSignedInt32("1\xE4\xB8\xAD"));
}

TEST_F(BugScanRobustnessUT, IsSignedInt32RejectsLeadingWhitespace) {
  EXPECT_TRUE(StringUtils::IsSignedInt32("0"));
  EXPECT_TRUE(StringUtils::IsSignedInt32("+123"));
  EXPECT_TRUE(StringUtils::IsSignedInt32("-2147483648"));
  EXPECT_TRUE(StringUtils::IsSignedInt32("2147483647"));
  // stoi silently skips leading whitespace, so the first character must still be validated
  EXPECT_FALSE(StringUtils::IsSignedInt32(" 123"));
  EXPECT_FALSE(StringUtils::IsSignedInt32("\t42"));
  EXPECT_FALSE(StringUtils::IsSignedInt32("\n0"));
  EXPECT_FALSE(StringUtils::IsSignedInt32("\r99"));
  EXPECT_FALSE(StringUtils::IsSignedInt32("- 12"));
  EXPECT_FALSE(StringUtils::IsSignedInt32("12 3"));
}

// vsnprintf may return -1 (e.g. invalid wide char conversion), CreateErrorMsg must not
// wrap it into a huge size_t nor crash
TEST_F(BugScanRobustnessUT, CreateErrorMsgInvalidFormatReturnsEmpty) {
  auto msg = CreateErrorMsg("%lc", static_cast<wint_t>(0x80000000));
  EXPECT_TRUE(msg.empty());
}

TEST_F(BugScanRobustnessUT, CreateErrorMsgNormalFormat) {
  auto msg = CreateErrorMsg("value=%d", 42);
  ASSERT_FALSE(msg.empty());
  EXPECT_STREQ(msg.data(), "value=42");
}

// copying an AnyValue of allocated type goes through kOpClone and must keep the value
TEST_F(BugScanRobustnessUT, AnyValueCopyAllocatedTypeKeepsValue) {
  const std::vector<int64_t> origin = {1, 2, 3, 4};
  AnyValue src = AnyValue::CreateFrom(origin);
  ASSERT_FALSE(src.IsEmpty());
  AnyValue dst(src);
  ASSERT_FALSE(dst.IsEmpty());
  std::vector<int64_t> copied;
  EXPECT_EQ(dst.GetValue(copied), GRAPH_SUCCESS);
  EXPECT_EQ(copied, origin);
  std::vector<int64_t> moved_src;
  EXPECT_EQ(src.GetValue(moved_src), GRAPH_SUCCESS);
  EXPECT_EQ(moved_src, origin);
}

// SetWorkspaceSizes must fail gracefully when the extended output chain is absent
TEST_F(BugScanRobustnessUT, SetWorkspaceSizesWithoutOutputChainFails) {
  gert::OpKernelContextBuilder ctx_builder;
  gert::StorageShape shape0 = {{10, 20}, {10, 20}};
  auto holder = ctx_builder.OpType("Add")
                    .OpName("add_1")
                    .IONum(2, 1)
                    .InputTensorDesc(0, ge::DT_FLOAT16, ge::FORMAT_ND, ge::FORMAT_ND)
                    .InputTensorDesc(1, ge::DT_FLOAT16, ge::FORMAT_ND, ge::FORMAT_ND)
                    .OutputTensorDesc(0, ge::DT_FLOAT16, ge::FORMAT_ND, ge::FORMAT_ND)
                    .Inputs({&shape0, &shape0})
                    .Outputs({&shape0})
                    .Build();
  auto *context = reinterpret_cast<gert::OpExecutePrepareContext *>(holder.GetContext());
  ASSERT_NE(context, nullptr);
  EXPECT_EQ(context->SetWorkspaceSizes({1024}), ge::GRAPH_FAILED);
}
}  // namespace
}  // namespace ge
