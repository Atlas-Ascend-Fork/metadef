/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "register/op_def.h"
#include "base/asc/opdef/op_def_impl.h"
#include "common/ge_common/debug/ge_log.h"

namespace ops {
OpAICPUDef::OpAICPUDef() : impl_(new (std::nothrow) OpAICPUDefImpl) {
  if (impl_ == nullptr) {                                            // LCOV_EXCL_LINE
    GELOGE(ge::GRAPH_FAILED, "Failed to allocate OpAICPUDefImpl.");  // LCOV_EXCL_LINE
    return;                                                          // LCOV_EXCL_LINE
  }
  this->Engine("DNN_VM_AICPU")
      .FlagPartial(false)
      .ComputeCost("100")
      .FlagAsync(false)
      .OpKernelLib("AICPUKernel")
      .KernelSo("libcpu_kernels.so")
      .FunctionName("RunCpuKernel")
      .UserDefined(false);
}

OpAICPUDef::OpAICPUDef(const OpAICPUDef &aicpu_config) : impl_(new (std::nothrow) OpAICPUDefImpl) {
  if (impl_ == nullptr || aicpu_config.impl_ == nullptr) {
    GELOGE(ge::GRAPH_FAILED, "Invalid OpAICPUDef implementation in copy construction.");
    return;
  }
  this->impl_->cfg_keys = aicpu_config.impl_->cfg_keys;
  this->impl_->cfg_info = aicpu_config.impl_->cfg_info;
}

OpAICPUDef::~OpAICPUDef() = default;

OpAICPUDef &OpAICPUDef::operator=(const OpAICPUDef &aicpu_def) {
  if (this != &aicpu_def && impl_ != nullptr && aicpu_def.impl_ != nullptr) {
    *this->impl_ = *aicpu_def.impl_;
  } else if (this != &aicpu_def) {
    GELOGE(ge::GRAPH_FAILED, "Invalid OpAICPUDef implementation in assignment.");
  }
  return *this;
}

void OpAICPUDef::AddCfgItem(const char *key, const char *value) {
  if (impl_ == nullptr) {
    return;
  }
  auto it = this->impl_->cfg_info.find(key);
  if (it == this->impl_->cfg_info.cend()) {
    this->impl_->cfg_keys.emplace_back(key);
  } else {
    this->impl_->cfg_info.erase(key);
  }
  this->impl_->cfg_info.emplace(key, value);
}

std::vector<ge::AscendString> &OpAICPUDef::GetCfgKeys(void) {
  static std::vector<ge::AscendString> empty;
  if (impl_ == nullptr) {
    return empty;
  }
  return this->impl_->cfg_keys;
}

std::map<ge::AscendString, ge::AscendString> &OpAICPUDef::GetCfgInfo(void) {
  static std::map<ge::AscendString, ge::AscendString> empty;
  if (impl_ == nullptr) {
    return empty;
  }
  return this->impl_->cfg_info;
}

ge::AscendString &OpAICPUDef::GetConfigValue(const char *key) {
  static ge::AscendString empty;
  if (impl_ == nullptr) {
    return empty;
  }
  return this->impl_->cfg_info[key];
}

OpAICPUDef &OpAICPUDef::Engine(const char *value) {
  this->AddCfgItem("opInfo.engine", value);
  return *this;
}

OpAICPUDef &OpAICPUDef::FlagPartial(bool flag) {
  this->AddCfgItem("opInfo.flagPartial", flag ? "True" : "False");
  return *this;
}

OpAICPUDef &OpAICPUDef::ComputeCost(const char *value) {
  this->AddCfgItem("opInfo.computeCost", value);
  return *this;
}

OpAICPUDef &OpAICPUDef::FlagAsync(bool flag) {
  this->AddCfgItem("opInfo.flagAsync", flag ? "True" : "False");
  return *this;
}

OpAICPUDef &OpAICPUDef::OpKernelLib(const char *value) {
  this->AddCfgItem("opInfo.opKernelLib", value);
  return *this;
}

OpAICPUDef &OpAICPUDef::KernelSo(const char *value) {
  this->AddCfgItem("opInfo.kernelSo", value);
  return *this;
}

OpAICPUDef &OpAICPUDef::FunctionName(const char *value) {
  this->AddCfgItem("opInfo.functionName", value);
  return *this;
}

OpAICPUDef &OpAICPUDef::UserDefined(bool flag) {
  this->AddCfgItem("opInfo.userDefined", flag ? "True" : "False");
  return *this;
}

OpAICPUDef &OpAICPUDef::ExtendCfgInfo(const char *key, const char *value) {
  this->AddCfgItem(key, value);
  return *this;
}

}  // namespace ops
