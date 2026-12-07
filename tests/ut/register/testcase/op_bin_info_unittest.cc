/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include <string>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fstream>
#include <dirent.h>
#include <elf.h>
#include "register/op_bin_info.h"
#include "op_bin_info_utils.h"

class OpBinInfoUT : public testing::Test {
 protected:
  void SetUp() {}
  void TearDown() {}
};

TEST_F(OpBinInfoUT, OpBinInfoFunc) {
  ops::OpInfo *opInfoTest = new ops::OpInfo();
  opInfoTest->push_back(std::make_tuple("input_tensor", "float32", reinterpret_cast<const uint8_t *>("data"),
                                        reinterpret_cast<const uint8_t *>("data" + 1)));

  ops::OpBinInfo binInfo("add", *opInfoTest);
  ge::AscendString opLibPath = ge::AscendString("Test");
  std::string targetPath = "/tmp/opp/path";
  uint32_t res = binInfo.Generate(&opLibPath, targetPath);
  EXPECT_EQ(res, 1);
  targetPath = "/usr";
  res = binInfo.Generate(&opLibPath, targetPath);
  EXPECT_EQ(res, 0);
  bool checkRes = ops::OpBinInfo::Check(targetPath);
  EXPECT_EQ(checkRes, 0);

  delete opInfoTest;
}

TEST_F(OpBinInfoUT, OpBinInfoFuncTrue) {
  ops::OpInfo *opInfoTest = new ops::OpInfo();
  opInfoTest->push_back(std::make_tuple("input_tensor", "float32", reinterpret_cast<const uint8_t *>("data"),
                                        reinterpret_cast<const uint8_t *>("data" + 1)));

  mode_t mode = 0777;
  mkdir("/tmp/opp/", mode);

  ops::OpBinInfo binInfo("add", *opInfoTest);
  ge::AscendString opLibPath = ge::AscendString("Test");
  std::string targetPath = "/tmp/opp/";
  uint32_t res = binInfo.Generate(&opLibPath, targetPath);
  EXPECT_EQ(res, 0);
  targetPath = "/usr";
  res = binInfo.Generate(&opLibPath, targetPath);
  EXPECT_EQ(res, 1);
  bool checkRes = ops::OpBinInfo::Check(targetPath);
  EXPECT_EQ(checkRes, 0);

  delete opInfoTest;
}

TEST_F(OpBinInfoUT, OpBinInfoGetParentPath) {
  std::string path = "1.txt";
  std::string parentDir = ops::GetParentPath(path);
  EXPECT_EQ(parentDir, "");
  path = "/usr/local/1.txt";
  parentDir = ops::GetParentPath(path);
  EXPECT_EQ(parentDir, "/usr/local");
}

TEST_F(OpBinInfoUT, OpBinInfoCreateSymlink) {
  std::string target = "./op_bin_info_unittest11.cc";
  std::string linkpath = "";
  bool ret = ops::CreateSymlink(target, linkpath);
  EXPECT_EQ(ret, false);
  target = "./op_bin_info_unittest.cc";
  linkpath = "/usr/local/1.txt";
  ret = ops::CreateSymlink(target, linkpath);
  EXPECT_EQ(ret, false);
}

TEST_F(OpBinInfoUT, OpBinInfoGetSystemArchitecture) {
  std::string arch;
  bool ret = ops::GetSystemArchitecture(arch);
  EXPECT_EQ(ret, true);
}

TEST_F(OpBinInfoUT, OpBinInfoGetBasePathByEnv) {
  std::string basePath;
  const char *ascendWorkPathEnv = "/usr/local/zzz/ccc";
  std::string currentTimestamp = "111";
  bool ret = ops::GetBasePathByEnv(basePath, ascendWorkPathEnv, currentTimestamp);
  EXPECT_EQ(ret, false);

  std::string basePath1;
  const char *ascendWorkPathEnv1 = "/123/345/321";
  std::string currentTimestamp1 = "111";
  bool ret1 = ops::GetBasePathByEnv(basePath1, ascendWorkPathEnv1, currentTimestamp1);
  EXPECT_EQ(ret1, false);
  ret1 = ops::CheckBasePathWritePermission(basePath1, ascendWorkPathEnv1, currentTimestamp1);
  EXPECT_EQ(ret1, false);
}

TEST_F(OpBinInfoUT, OpBinInfoRemoveDirectory) {
  std::string entryPath = "/123/345";
  bool ret = ops::RemoveDirectoryRecursively(entryPath);
  EXPECT_EQ(ret, true);

  entryPath = "/tmp/123/345";
  mode_t mode = 0444;
  mkdir("/tmp/123/345", mode);
  ret = ops::RemoveDirectoryRecursively(entryPath);
  EXPECT_EQ(ret, true);
}

TEST_F(OpBinInfoUT, OpBinInfoIsDirectoryEmpty) {
  std::string entryPath = "/123/345";
  bool ret = ops::IsDirectoryEmpty(entryPath);
  EXPECT_EQ(ret, true);

  entryPath = "/tmp/123/345";
  mode_t mode = 0000;
  mkdir("/tmp/123/345", mode);
  ret = ops::IsDirectoryEmpty(entryPath);
  EXPECT_EQ(ret, true);
}

TEST_F(OpBinInfoUT, IsDirectoryEmptyWithHiddenFilesOnly) {
  const std::string testDir = "/tmp/op_bin_info_hidden_files";
  system(("rm -rf " + testDir).c_str());
  system(("mkdir -p " + testDir).c_str());

  // 真正的空目录
  EXPECT_TRUE(ops::IsDirectoryEmpty(testDir));

  // 只含隐藏文件：判定为空会让调用方的 rmdir 以 ENOTEMPTY 失败
  system(("touch " + testDir + "/.keep").c_str());
  EXPECT_FALSE(ops::IsDirectoryEmpty(testDir));
  EXPECT_NE(rmdir(testDir.c_str()), 0);

  system(("rm -rf " + testDir).c_str());
}

TEST_F(OpBinInfoUT, OpBinInfoWriteBinaryFileNoFile) {
  std::string Path = "/no_file";
  const uint8_t *start = nullptr;
  const uint8_t *end = nullptr;
  EXPECT_NO_THROW(ops::WriteBinaryFile(Path, start, end));
}

TEST_F(OpBinInfoUT, RemoveDirectoryRecursivelyFailedOpen) {
  system("mkdir /tmp/restricted_dir");
  std::string Path = "/tmp/restricted_dir";
  EXPECT_EQ(ops::RemoveDirectoryRecursively(Path), true);
  EXPECT_EQ(ops::IsDirectoryEmpty(Path), true);
  system("mkdir /tmp/test");
  system("touch /tmp/test/file.txt");
  Path = "/tmp/test";
  EXPECT_EQ(ops::IsDirectoryEmpty(Path), false);
  system("rm -rf /tmp/restricted_dir");
  system("rm -rf /tmp/test");
}

TEST_F(OpBinInfoUT, GetSystemArchitecture) {
  std::string arch;
  setenv("SYSTEM_PROCESSOR", "x86_64", 1);
  bool ret = ops::GetSystemArchitecture(arch);
  EXPECT_EQ(ret, true);
  EXPECT_EQ(arch, "x86_64");
  unsetenv("SYSTEM_PROCESSOR");
}

TEST_F(OpBinInfoUT, CheckCloseDir) {
  const std::string testDir = "/tmp/test_closedir_double_close";
  system(("mkdir -p " + testDir).c_str());
  DIR *dir = opendir(testDir.c_str());
  ASSERT_NE(dir, nullptr) << "Failed to open directory: " << testDir;
  int fd = dirfd(dir);
  ASSERT_NE(fd, -1) << "Failed to get directory file descriptor";
  close(fd);
  EXPECT_NO_THROW(ops::CheckCloseDir(dir, __FILE__, __LINE__, __FUNCTION__));
  system(("rm -rf " + testDir).c_str());
}

namespace {
constexpr const char *kElfCheckTestDir = "/tmp/op_bin_info_check_ut";

void WriteRawFile(const std::string &path, const std::string &content) {
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(content.data(), static_cast<std::streamsize>(content.size()));
  ofs.close();
}

// 合成一个最小 ELF 文件，避免用例依赖运行环境里某个具体的 so 路径
struct SyntheticElfSpec {
  uint8_t ei_class;
  uint16_t e_type;
  uint16_t e_phnum;
  uint16_t e_phentsize;
  uint32_t p_type;
};

void WriteSyntheticElf(const std::string &path, const SyntheticElfSpec &spec) {
  Elf64_Ehdr ehdr{};
  ehdr.e_ident[EI_MAG0] = 0x7F;
  ehdr.e_ident[EI_MAG1] = 'E';
  ehdr.e_ident[EI_MAG2] = 'L';
  ehdr.e_ident[EI_MAG3] = 'F';
  ehdr.e_ident[EI_CLASS] = spec.ei_class;
  ehdr.e_ident[EI_DATA] = ELFDATA2LSB;
  ehdr.e_ident[EI_VERSION] = EV_CURRENT;
  ehdr.e_type = spec.e_type;
  ehdr.e_version = EV_CURRENT;
  ehdr.e_phoff = sizeof(Elf64_Ehdr);
  ehdr.e_phentsize = spec.e_phentsize;
  ehdr.e_phnum = spec.e_phnum;

  Elf64_Phdr phdr{};
  phdr.p_type = spec.p_type;

  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(reinterpret_cast<const char *>(&ehdr), static_cast<std::streamsize>(sizeof(ehdr)));
  ofs.write(reinterpret_cast<const char *>(&phdr), static_cast<std::streamsize>(sizeof(phdr)));
  ofs.close();
}

std::string ElfCasePath(const std::string &name) {
  return std::string(kElfCheckTestDir) + "/" + name;
}
}  // namespace

TEST_F(OpBinInfoUT, CheckOnUnreachableInputs) {
  system((std::string("mkdir -p ") + kElfCheckTestDir).c_str());

  // 0 字节文件：read 读不满，不能继续使用 ehdr
  const std::string emptyPath = ElfCasePath("empty.so");
  WriteRawFile(emptyPath, "");
  EXPECT_FALSE(ops::OpBinInfo::Check(emptyPath));

  // 短文件：不足一个 Elf64_Ehdr
  const std::string shortPath = ElfCasePath("short.so");
  WriteRawFile(shortPath, "hello");
  EXPECT_FALSE(ops::OpBinInfo::Check(shortPath));

  // 长度足够但魔数不对
  const std::string notElfPath = ElfCasePath("not_elf.so");
  WriteRawFile(notElfPath, std::string(128U, 'a'));
  EXPECT_FALSE(ops::OpBinInfo::Check(notElfPath));

  // 目录与不存在的路径
  EXPECT_FALSE(ops::OpBinInfo::Check(kElfCheckTestDir));
  EXPECT_FALSE(ops::OpBinInfo::Check(ElfCasePath("not_exist.so")));

  system((std::string("rm -rf ") + kElfCheckTestDir).c_str());
}

TEST_F(OpBinInfoUT, CheckOnElf32) {
  system((std::string("mkdir -p ") + kElfCheckTestDir).c_str());
  const std::string path = ElfCasePath("elf32.so");
  WriteSyntheticElf(path, {ELFCLASS32, ET_DYN, 1U, static_cast<uint16_t>(sizeof(Elf64_Phdr)), PT_LOAD});
  // 32 位 ELF 的 e_phoff/e_phnum 与 64 位布局不同，不能按 Elf64_Ehdr 解释
  EXPECT_FALSE(ops::OpBinInfo::Check(path));
  system((std::string("rm -rf ") + kElfCheckTestDir).c_str());
}

TEST_F(OpBinInfoUT, CheckOnInvalidProgramHeaderTable) {
  system((std::string("mkdir -p ") + kElfCheckTestDir).c_str());

  const std::string noPhdrPath = ElfCasePath("no_phdr.so");
  WriteSyntheticElf(noPhdrPath, {ELFCLASS64, ET_DYN, 0U, static_cast<uint16_t>(sizeof(Elf64_Phdr)), PT_LOAD});
  EXPECT_FALSE(ops::OpBinInfo::Check(noPhdrPath));

  const std::string badEntSizePath = ElfCasePath("bad_phentsize.so");
  WriteSyntheticElf(badEntSizePath, {ELFCLASS64, ET_DYN, 1U, 1U, PT_LOAD});
  EXPECT_FALSE(ops::OpBinInfo::Check(badEntSizePath));

  system((std::string("rm -rf ") + kElfCheckTestDir).c_str());
}

TEST_F(OpBinInfoUT, CheckOnValidSharedObject) {
  system((std::string("mkdir -p ") + kElfCheckTestDir).c_str());
  const std::string path = ElfCasePath("valid.so");
  WriteSyntheticElf(path, {ELFCLASS64, ET_DYN, 1U, static_cast<uint16_t>(sizeof(Elf64_Phdr)), PT_LOAD});
  EXPECT_TRUE(ops::OpBinInfo::Check(path));
  system((std::string("rm -rf ") + kElfCheckTestDir).c_str());
}

TEST_F(OpBinInfoUT, CheckOnExecutableInputs) {
  system((std::string("mkdir -p ") + kElfCheckTestDir).c_str());

  const std::string execPath = ElfCasePath("exec.so");
  WriteSyntheticElf(execPath, {ELFCLASS64, ET_EXEC, 1U, static_cast<uint16_t>(sizeof(Elf64_Phdr)), PT_LOAD});
  EXPECT_FALSE(ops::OpBinInfo::Check(execPath));

  const std::string interpPath = ElfCasePath("interp.so");
  WriteSyntheticElf(interpPath, {ELFCLASS64, ET_DYN, 1U, static_cast<uint16_t>(sizeof(Elf64_Phdr)), PT_INTERP});
  EXPECT_FALSE(ops::OpBinInfo::Check(interpPath));

  system((std::string("rm -rf ") + kElfCheckTestDir).c_str());
}
