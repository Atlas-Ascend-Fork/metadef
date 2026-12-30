/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "base/context_builder/op_context_builder_impl.h"

#include "graph/debug/ge_util.h"
#include "base/attr/attrs_to_buffer.h"
namespace gert {
ge::graphStatus ContextBuilderImpl::SetCompileTimeTd(const ContextTensorDesc &desc, CompileTimeTensorDesc &td) const {
  td.SetDataType(desc.dtype);
  td.SetOriginFormat(desc.origin_format);
  td.SetStorageFormat(desc.storage_format);
  td.SetExpandDimsType(desc.expand_dims_type);
  return ge::GRAPH_SUCCESS;
}

ge::graphStatus ContextBuilderImpl::InitIOInstanceInfo(ComputeNodeInfo &compute_node_info) {
  size_t input_index = 0U;
  for (size_t i = 0U; i < op_info_.input_instance.size(); ++i) {
    const size_t instance_num = op_info_.input_instance[i];
    auto input_ins_info = compute_node_info.MutableInputInstanceInfo(i);
    GE_ASSERT_NOTNULL(input_ins_info, "Input instance info [%zu] is null", i);
    input_ins_info->SetInstantiationNum(static_cast<uint32_t>(instance_num));
    input_ins_info->SetInstanceStart(static_cast<uint32_t>(input_index));
    input_index += instance_num;
  }

  size_t output_index = 0U;
  for (size_t i = 0U; i < op_info_.output_instance.size(); ++i) {
    const size_t instance_num = op_info_.output_instance[i];
    auto output_ins_info = compute_node_info.MutableOutputInstanceInfo(i);
    GE_ASSERT_NOTNULL(output_ins_info, "Output instance info [%zu] is null", i);
    output_ins_info->SetInstantiationNum(static_cast<uint32_t>(instance_num));
    output_ins_info->SetInstanceStart(static_cast<uint32_t>(output_index));
    output_index += instance_num;
  }
  return ge::GRAPH_SUCCESS;
}

ge::graphStatus ContextBuilderImpl::InitCompileTimeTD(ComputeNodeInfo &compute_node_info) {
  for (size_t i = 0U; i < compute_node_info.GetInputsNum(); ++i) {
    const auto &ctx_io_desc = op_info_.input_tensor_descs[i];
    auto td = compute_node_info.MutableInputTdInfo(i);
    GE_ASSERT_NOTNULL(td, "tensor desc in compute node info is null");
    (void)SetCompileTimeTd(ctx_io_desc, *td);
  }

  for (size_t i = 0U; i < compute_node_info.GetOutputsNum(); ++i) {
    const auto &ctx_io_desc = op_info_.output_tensor_descs[i];
    auto td = compute_node_info.MutableOutputTdInfo(i);
    GE_ASSERT_NOTNULL(td, "tensor desc in compute node info is null");
    (void)SetCompileTimeTd(ctx_io_desc, *td);
  }
  return ge::SUCCESS;
}

std::unique_ptr<uint8_t[]> ContextBuilderImpl::CreateComputeNodeInfoImpl(const std::unique_ptr<uint8_t[]> &attr_buf,
                                                                         size_t attr_size, const OpInfo &op_info,
                                                                         std::vector<std::string> &string_pool,
                                                                         size_t &total_size) {
  const size_t ir_input_num = op_info.input_ir_num;
  const size_t ir_output_num = op_info.output_ir_num;
  const size_t input_num = op_info.input_instance_num;
  const size_t output_num = op_info.output_instance_num;
  GELOGD("opinfo: %s(%s), ir_input_num:%zu, ir_output_num:%zu, input_num:%zu, output_num:%zu.", op_info.op_name.c_str(),
         op_info.op_type.c_str(), ir_input_num, ir_output_num, input_num, output_num);
  GE_ASSERT_SUCCESS(ComputeNodeInfo::CalcSize(ir_input_num, ir_output_num, input_num, output_num, total_size));
  GE_ASSERT_TRUE(!ge::AddOverflow(total_size, attr_size, total_size));
  auto compute_node_info_holder = ge::ComGraphMakeUnique<uint8_t[]>(total_size);
  GE_ASSERT_NOTNULL(compute_node_info_holder, "Create compute node info holder failed");

  const auto idx = string_pool.size();
  (void)string_pool.emplace_back(op_info.op_name);
  (void)string_pool.emplace_back(op_info.op_type);

  auto compute_node_info = ge::PtrToPtr<uint8_t, ComputeNodeInfo>(compute_node_info_holder.get());
  compute_node_info->Init(ir_input_num, ir_output_num, input_num, output_num, attr_size, string_pool[idx].c_str(),
                          string_pool[idx + 1].c_str());

  auto ret = InitIOInstanceInfo(*compute_node_info);
  GE_ASSERT_SUCCESS(ret, "Init input instance info for node:%s failed.", op_info.op_name.c_str());

  ret = InitCompileTimeTD(*compute_node_info);
  GE_ASSERT_SUCCESS(ret, "Init compile time tensor desc for node:%s failed.", op_info.op_name.c_str());

  auto attr = compute_node_info->MutableAttrs();
  const uint64_t offset = ge::PtrToPtr<RuntimeAttrs, uint8_t>(attr) - compute_node_info_holder.get();
  GE_ASSERT_TRUE(
      static_cast<size_t>(offset) <= total_size,
      "Failed to create kernel context extend info, the offset of attr %zu beyond the total size of ExtendInfo %zu",
      offset, total_size);
  const size_t remain_size = total_size - static_cast<size_t>(offset);
  const uint64_t outputs_ins_info_size = compute_node_info->GetIrOutputsNum() * sizeof(AnchorInstanceInfo);
  GE_ASSERT_TRUE(outputs_ins_info_size <= remain_size,
                 "Failed to create kernel context extend info, the outputs ins info size %llu beyond the remain size "
                 "of ExtendInfo %zu",
                 outputs_ins_info_size, remain_size);
  const uint64_t attr_dst_size = remain_size - static_cast<size_t>(outputs_ins_info_size);
  ret = memcpy_s(ge::PtrToPtr<RuntimeAttrs, uint8_t>(attr), attr_dst_size, attr_buf.get(), attr_size);
  GE_ASSERT_SUCCESS(ret, "memcpy_s failed, copy size is %zu, dst size is %llu", attr_size, attr_dst_size);
  GELOGI("Node %s, compute_node_info attr_size %zu, outputs_ins_info_size:%zu, offset:%zu, total_size:%zu.",
         op_info.op_name.c_str(), attr_size, outputs_ins_info_size, offset, total_size);
  return compute_node_info_holder;
}
ge::graphStatus ContextBuilderImpl::CreateComputeNodeInfo(ContextHolderImpl &holder) {
  GE_ASSERT_TRUE((!op_info_.op_type.empty()) && (!op_info_.op_name.empty()) && (op_info_.input_ir_num != 0) &&
                     (op_info_.output_ir_num != 0),
                 "Invalid params, op_type: %s, op_name: %s, input_num: %u, output_num: %u", op_info_.op_type.c_str(),
                 op_info_.op_name.c_str(), op_info_.input_ir_num, op_info_.output_ir_num);
  size_t attr_size = 0U;
  auto attr_buf = bg::CreateAttrBufferWithAttrs(op_info_.attrs, attr_size);
  GE_ASSERT_NOTNULL(attr_buf, "Create attr buffer failed, op_name: %s, op_type: %s.", op_info_.op_name.c_str(),
                    op_info_.op_type.c_str());

  size_t total_size = 0U;
  holder.compute_node_info_holder_ =
      CreateComputeNodeInfoImpl(attr_buf, attr_size, op_info_, holder.string_pool_, total_size);
  GE_ASSERT_NOTNULL(holder.compute_node_info_holder_, "Create compute node info failed, op_name: %s, op_type: %s.",
                    op_info_.op_name.c_str(), op_info_.op_type.c_str());
  return ge::GRAPH_SUCCESS;
}

bool ContextBuilderImpl::AppendTensorValues(const std::vector<gert::Tensor *> &tensors, const char *kind,
                                            SlotValues &values) {
  for (size_t i = 0; i < tensors.size(); ++i) {
    if (tensors[i] == nullptr) {
      GELOGE(ge::PARAM_INVALID, "%s tensor at index %zu is nullptr", kind, i);
      return false;
    }
  }
  for (const auto *tensor : tensors) {
    (void)values.emplace_back(tensor, nullptr);
  }
  return true;
}

bool ContextBuilderImpl::SetInputTensorValues(const std::vector<gert::Tensor *> &tensors) {
  input_tensors_valid_ = AppendTensorValues(tensors, "input", input_values_);
  return input_tensors_valid_;
}

bool ContextBuilderImpl::SetOutputTensorValues(const std::vector<gert::Tensor *> &tensors) {
  output_tensors_valid_ = AppendTensorValues(tensors, "output", output_values_);
  return output_tensors_valid_;
}

ge::graphStatus ContextBuilderImpl::BuildCtx(ContextHolderImpl &holder) {
  return BuildCtx(holder, input_values_, output_values_);
}

ge::graphStatus ContextBuilderImpl::BuildCtx(ContextHolderImpl &holder, const SlotValues &inputs,
                                             const SlotValues &outputs) {
  const auto in_size = inputs.size();
  const auto out_size = outputs.size();
  const uint64_t io_size = in_size + out_size;
  const uint64_t size = sizeof(KernelRunContext) + sizeof(Chain *) * (io_size);
  holder.context_holder_ = std::make_unique<uint8_t[]>(size);
  GE_ASSERT_NOTNULL(holder.context_holder_, "Create context holder failed.");

  holder.context_ = ge::PtrToPtr<uint8_t, KernelContext>(holder.context_holder_.get());
  auto kernel_run_context = holder.context_->GetContext();
  kernel_run_context->input_size = in_size;
  kernel_run_context->output_size = out_size;
  kernel_run_context->compute_node_info = holder.compute_node_info_holder_.get();
  kernel_run_context->output_start = &(kernel_run_context->values[kernel_run_context->input_size]);
  holder.value_holder_.resize(io_size);
  for (size_t i = 0UL; i < holder.value_holder_.size(); ++i) {
    kernel_run_context->values[i] = ge::PtrToPtr<Chain, AsyncAnyValue>(&holder.value_holder_[i]);
  }
  for (size_t i = 0UL; i < in_size; ++i) {
    holder.value_holder_[i].Set(const_cast<void *>(inputs[i].first), inputs[i].second);
  }
  for (size_t i = 0UL; i < out_size; ++i) {
    holder.value_holder_[in_size + i].Set(const_cast<void *>(outputs[i].first), outputs[i].second);
  }
  return ge::GRAPH_SUCCESS;
}
}  // namespace gert
