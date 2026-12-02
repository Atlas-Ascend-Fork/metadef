/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "base/context_builder/op_tiling_context_builder.h"
#include "base/context_builder/op_context_builder_impl.h"
#include "base/context_builder/context_holder_builder.h"
#include "common/ge_common/util.h"
#include <memory>
#include "graph/debug/ge_util.h"

namespace {
constexpr int32_t kDisableDeterministic = 0;
constexpr int32_t kEnableDeterministic = 1;
constexpr int32_t kEnableStrongConsistency = 2;
constexpr int32_t kEnableBatchConsistency = 3;

uint32_t ValidateDeterministicLevel(const int32_t deterministic_level) {
  if (deterministic_level == kDisableDeterministic || deterministic_level == kEnableDeterministic ||
      deterministic_level == kEnableStrongConsistency || deterministic_level == kEnableBatchConsistency) {
    return ge::GRAPH_SUCCESS;
  }
  GELOGE(ge::PARAM_INVALID, "Deterministic level value is invalid, expect %d, %d, %d or %d, but got %d",
         kDisableDeterministic, kEnableDeterministic, kEnableStrongConsistency, kEnableBatchConsistency,
         deterministic_level);
  return ge::GRAPH_PARAM_INVALID;
}
}  // namespace

namespace gert {
class OpTilingContextBuilderImpl : public ContextBuilderImpl {
 public:
  using ContextBuilderImpl::ContextBuilderImpl;
  ~OpTilingContextBuilderImpl() override {
    SetTilingData(nullptr, nullptr);
  }

  std::unique_ptr<ContextHolderImpl> BuildTilingContext() {
    GE_ASSERT_NOTNULL(tiling_info_.compile_info_, "Compile info is nullptr");
    GE_ASSERT_NOTNULL(tiling_info_.platform_info_, "Platform info is nullptr");
    GE_ASSERT_TRUE(input_tensors_valid_ && output_tensors_valid_, "Invalid tiling tensor configuration");
    GE_ASSERT_TRUE(input_values_.size() <= op_info_.input_instance_num, "Expected at most %u input tensors, got %zu",
                   op_info_.input_instance_num, input_values_.size());
    GE_ASSERT_TRUE(output_values_.size() <= op_info_.output_instance_num, "Expected at most %u output tensors, got %zu",
                   op_info_.output_instance_num, output_values_.size());

    auto holder = ge::ComGraphMakeUnique<ContextHolderImpl>();
    GE_ASSERT_NOTNULL(holder, "Create ContextHolderImpl failed.");
    GE_ASSERT_SUCCESS(CreateComputeNodeInfo(*holder), "Create compute node info failed.");
    SlotValues inputs;
    const size_t tensor_slot_count = static_cast<size_t>(op_info_.input_instance_num) + op_info_.output_instance_num;
    inputs.reserve(tensor_slot_count + 6U);
    // Keep supplied tensors in order and pad only at the end of each list to preserve CNI offsets.
    (void)inputs.insert(inputs.end(), input_values_.begin(), input_values_.end());
    inputs.resize(op_info_.input_instance_num);
    (void)inputs.insert(inputs.end(), output_values_.begin(), output_values_.end());
    inputs.resize(tensor_slot_count);
    (void)inputs.emplace_back(tiling_info_.compile_info_, nullptr);   // TilingCompileInfo
    (void)inputs.emplace_back(tiling_info_.platform_info_, nullptr);  // PlatformInfo
    (void)inputs.emplace_back(nullptr, nullptr);                      // PrepareTilingFrameworkData
    (void)inputs.emplace_back(reinterpret_cast<void *>(tiling_info_.deterministic_), nullptr);  // Deterministic
    (void)inputs.emplace_back(reinterpret_cast<void *>(tiling_info_.deterministic_level_),
                              nullptr);  // DeterministicLevel
    (void)inputs.emplace_back(reinterpret_cast<void *>(static_cast<uintptr_t>(tiling_info_.pcie_through_flag_)),
                              nullptr);  // PcieThroughFlag
    SlotValues outputs(TilingContext::kOutputNum);
    outputs[TilingContext::kOutputTilingData] = tiling_info_.tiling_data_;
    outputs[TilingContext::kOutputWorkspace] = std::make_pair(tiling_info_.workspace_, nullptr);
    outputs[TilingContext::kOutputSimtBlockDim] = std::make_pair(tiling_info_.simt_block_dim, nullptr);
    outputs[TilingContext::kOutputSimtGridDim] = std::make_pair(tiling_info_.simt_grid_dim, nullptr);
    GE_ASSERT_SUCCESS(BuildCtx(*holder, inputs, outputs), "BuildCtx failed.");
    if (tiling_info_.tiling_data_.second != nullptr) {
      tiling_info_.tiling_data_ = {nullptr, nullptr};
    }
    return holder;
  }
};
static_assert(sizeof(OpTilingContextBuilderImpl) == sizeof(ContextBuilderImpl),
              "OpTilingContextBuilderImpl size error");

OpTilingContextBuilder::OpTilingContextBuilder() : OpContextBuilderBase<OpTilingContextBuilder>() {
  impl_ = ge::ComGraphMakeUnique<OpTilingContextBuilderImpl>();
}

OpTilingContextBuilder::~OpTilingContextBuilder() = default;

OpTilingContextBuilder &OpTilingContextBuilder::CompileInfo(const void *compile_info) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetCompiledInfo(compile_info);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::PlatformInfo(const void *platform_info) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetPlatformInfo(platform_info);
  return *this;
}
OpTilingContextBuilder &OpTilingContextBuilder::Deterministic(int32_t deterministic) {
  if (deterministic != kDisableDeterministic && deterministic != kEnableDeterministic) {
    GELOGE(ge::PARAM_INVALID, "Deterministic value is invalid, expect %d or %d, but got %d", kDisableDeterministic,
           kEnableDeterministic, deterministic);
    return *this;
  }
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetDeterministic(deterministic);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::DeterministicLevel(int32_t deterministic_level) {
  if (ValidateDeterministicLevel(deterministic_level) != ge::GRAPH_SUCCESS) {
    return *this;
  }
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetDeterministicLevel(deterministic_level);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::SetPcieThroughFlag(bool flag) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetPcieThroughFlag(flag);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::TilingData(const gert::TilingData *tiling_data,
                                                           gert::Chain::Deleter deleter) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetTilingData(tiling_data, deleter);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::TilingDataSize(size_t tiling_data_size) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  auto tiling_data = TilingData::CreateCap(tiling_data_size);
  static auto delete_tiling_data = [](void *data) {
    if (data != nullptr) {
      delete[] static_cast<uint8_t *>(data);
    }
  };
  impl_->SetTilingData(tiling_data.release(), delete_tiling_data);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::Workspace(const gert::ContinuousVector *workspace) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetWorkspace(workspace);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::SimtBlockDim(const gert::Dim3 *block_dim) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetSimtBlockDim(block_dim);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::SimtGridDim(const gert::Dim3 *grid_dim) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  impl_->SetSimtGridDim(grid_dim);
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::InputTensors(const std::vector<gert::Tensor *> &inputs) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  if (!impl_->SetInputTensorValues(inputs)) {
    return *this;
  }
  for (size_t i = 0; i < inputs.size(); ++i) {
    MutableInputDataType(i) = inputs[i]->GetDataType();
    MutableInputOriginalFormat(i) = inputs[i]->GetOriginFormat();
    MutableInputStorageFormat(i) = inputs[i]->GetStorageFormat();
    MutableInputExpandDimsType(i) = inputs[i]->GetExpandDimsType();
  }
  return *this;
}

OpTilingContextBuilder &OpTilingContextBuilder::OutputTensors(const std::vector<gert::Tensor *> &outputs) {
  GE_CHECK_NOTNULL_EXEC(impl_, return *this);
  if (!impl_->SetOutputTensorValues(outputs)) {
    return *this;
  }
  for (size_t i = 0; i < outputs.size(); ++i) {
    MutableOutputDataType(i) = outputs[i]->GetDataType();
    MutableOutputOriginalFormat(i) = outputs[i]->GetOriginFormat();
    MutableOutputStorageFormat(i) = outputs[i]->GetStorageFormat();
    MutableOutputExpandDimsType(i) = outputs[i]->GetExpandDimsType();
  }
  return *this;
}

ContextHolder<TilingContext> OpTilingContextBuilder::Build() {
  GE_CHECK_NOTNULL_EXEC(impl_, return ContextHolder<TilingContext>());
  auto ctx_holder_impl = static_cast<OpTilingContextBuilderImpl *>(impl_.get())->BuildTilingContext();
  auto holder_void = ContextHolderBuilder::Create(std::move(ctx_holder_impl));
  return ContextHolder<TilingContext>(std::move(holder_void));
}

}  // namespace gert

#ifdef __cplusplus
extern "C" {
#endif

uint32_t gert_TilingContextBuilder_SetDeterministicLevel(void *builder, int32_t deterministic_level) {
  if (builder == nullptr) {
    GELOGE(ge::PARAM_INVALID, "Builder is null");
    return ge::GRAPH_PARAM_INVALID;
  }

  const auto validate_result = ValidateDeterministicLevel(deterministic_level);
  if (validate_result != ge::GRAPH_SUCCESS) {
    return validate_result;
  }

  auto *tiling_builder = static_cast<gert::OpTilingContextBuilder *>(builder);
  (void)tiling_builder->DeterministicLevel(deterministic_level);

  return ge::GRAPH_SUCCESS;
}

uint32_t gert_TilingContextBuilder_SetSimtBlockDim(void *builder, const gert::Dim3 *block_dim) {
  if (builder == nullptr) {
    GELOGE(ge::PARAM_INVALID, "Builder is null");
    return ge::GRAPH_PARAM_INVALID;
  }

  auto *tiling_builder = static_cast<gert::OpTilingContextBuilder *>(builder);
  (void)tiling_builder->SimtBlockDim(block_dim);

  return ge::GRAPH_SUCCESS;
}

uint32_t gert_TilingContextBuilder_SetSimtGridDim(void *builder, const gert::Dim3 *grid_dim) {
  if (builder == nullptr) {
    GELOGE(ge::PARAM_INVALID, "Builder is null");
    return ge::GRAPH_PARAM_INVALID;
  }
  auto *tiling_builder = static_cast<gert::OpTilingContextBuilder *>(builder);
  (void)tiling_builder->SimtGridDim(grid_dim);

  return ge::GRAPH_SUCCESS;
}

#ifdef __cplusplus
}
#endif
