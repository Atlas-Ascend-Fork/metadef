#!/bin/bash
# -----------------------------------------------------------------------------------------------------------
# Copyright (c) 2025 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# -----------------------------------------------------------------------------------------------------------

set -e

BASEPATH=$(cd "$(dirname $0)/.."; pwd)
OUTPUT_PATH="${BASEPATH}/output"
BUILD_RELATIVE_PATH="build"

# print usage message
usage() {
  echo "Usage:"
  echo "  sh run_test.sh [-h | --help] [-v | --verbose] [-j<N>]"
  echo "                 [-u | --ut] [-c | --cov]"
  echo "                 [--cann_3rd_lib_path=<PATH>]"
  echo ""
  echo "Options:"
  echo "    -h, --help       Print usage"
  echo "    -v, --verbose    Display build command"
  echo "    -j<N>            Set the number of threads used for building Metadef llt, default 8"
  echo "    -u, --ut         Build and execute ut"
  echo "    -c, --cov        Build ut with coverage tag"
  echo "                     Please ensure that the environment has correctly installed lcov, gcov, and genhtml."
  echo "                     and the version matched gcc/g++."
  echo "    --cann_3rd_lib_path=<PATH>"
  echo "                     Set third_party package install path, default ./output/third_party"
  echo ""
}

# parse and set options
checkopts() {
  VERBOSE=""
  THREAD_NUM=8
  ENABLE_METADEF_UT="off"
  ENABLE_METADEF_ST="off"
  ENABLE_METADEF_COV="off"
  GE_ONLY="on"
  CANN_3RD_LIB_PATH="$BASEPATH/output/third_party"
  CMAKE_BUILD_TYPE="Release"

  # Process the options
  parsed_args=$(getopt -a -o ucj:hv -l ut,cov,help,verbose,cann_3rd_lib_path: -- "$@") || {
    usage
    exit 1
  }

  eval set -- "$parsed_args"

  while true; do
    case "$1" in
      -u | --ut)
        ENABLE_METADEF_UT="on"
        GE_ONLY="off"
        shift
        ;;
      -c | --cov)
        ENABLE_METADEF_COV="on"
        GE_ONLY="off"
        shift
        ;;
      -h | --help)
        usage
        exit 0
        ;;
      -j)
        case "$2" in
          ''|0*|*[!0-9]*)
            usage && echo "Error: Invalid thread count '$2' for option '$1', expected a positive integer" && exit 1
            ;;
        esac
        THREAD_NUM="$2"
        shift 2
        ;;
      -v | --verbose)
        VERBOSE="VERBOSE=1"
        shift
        ;;
      --cann_3rd_lib_path)
        if [ -z "$2" ]; then
          usage && echo "Error: Option '$1' requires a non-empty path" && exit 1
        fi
        CANN_3RD_LIB_PATH="$(realpath -- "$2")"
        shift 2
        ;;
      --)
        shift
        break
        ;;
      *)
        echo "Undefined option: $1"
        usage
        exit 1
        ;;
    esac
  done

  if [ -n "$ASCEND_HOME_PATH" ]; then
    ASCEND_INSTALL_PATH="$ASCEND_HOME_PATH"
  else
    echo "Error: No environment variable 'ASCEND_HOME_PATH' was found, please check the cann environment configuration."
    exit 1
  fi
}

mk_dir() {
  local create_dir="$1"  # the target to make
  mkdir -pv "${create_dir}"
  echo "created ${create_dir}"
}

# Metadef llt build start
cmake_generate_make() {
  local build_path="$1"
  shift
  local cmake_args="$*"
  mk_dir "${build_path}"
  cd "${build_path}"
  echo "${cmake_args}"
  cmake "$@" ..
  if [ 0 -ne $? ]; then
    echo "execute command: cmake ${cmake_args} .. failed."
    exit 1
  fi
}

# create build path
build_metadef() {
  echo "create build directory and build Metadef llt"
  cd "${BASEPATH}"

  if [[ "X$ENABLE_METADEF_UT" = "Xon" || "X$ENABLE_METADEF_COV" = "Xon" ]]; then
    BUILD_RELATIVE_PATH="build_gcov"
    CMAKE_BUILD_TYPE="GCOV"
  fi

  BUILD_PATH="${BASEPATH}/${BUILD_RELATIVE_PATH}/"

  # 若上次构建成功后 output/third_party/lib_cache 被清理, 构建目录中残留的 ExternalProject
  # stamp 会误判三方库已安装而跳过重装, 导致链接失败(如 cannot find libascend_protobuf.so)。
  # 此时删除过期构建目录, 强制全量重建三方库。
  local protobuf_shared_lib="${CANN_3RD_LIB_PATH}/lib_cache/protobuf_shared/lib/libascend_protobuf.so"
  if [[ -d "${BUILD_PATH}" && ! -f "${protobuf_shared_lib}" ]]; then
    echo "Warning: '${protobuf_shared_lib}' not found, third-party libraries may have been cleaned."
    echo "         Removing stale build directory '${BUILD_PATH}' to force a full rebuild."
    rm -rf "${BUILD_PATH}"
  fi

  local -a CMAKE_ARGS=(
    -D "GE_ONLY=$GE_ONLY"
    -D "ENABLE_OPEN_SRC=True"
    -D "ENABLE_METADEF_UT=$ENABLE_METADEF_UT"
    -D "ENABLE_METADEF_ST=$ENABLE_METADEF_ST"
    -D "ENABLE_METADEF_COV=$ENABLE_METADEF_COV"
    -D "BUILD_WITHOUT_AIR=True"
    -D "ASCEND_INSTALL_PATH=$ASCEND_INSTALL_PATH"
    -D "CANN_3RD_LIB_PATH=$CANN_3RD_LIB_PATH"
    -D "CMAKE_BUILD_TYPE=$CMAKE_BUILD_TYPE"
    -D "CMAKE_INSTALL_PREFIX=$OUTPUT_PATH"
  )

  echo "CMAKE_ARGS is: ${CMAKE_ARGS[*]}"
  cmake_generate_make "${BUILD_PATH}" "${CMAKE_ARGS[@]}"

  if [[ "X$ENABLE_METADEF_UT" = "Xon" || "X$ENABLE_METADEF_COV" = "Xon" ]]; then
    make ut_metadef ut_register ut_infer_symbol_weak_fallback ut_exe_meta_device ut_sc_check ${VERBOSE} -j${THREAD_NUM}
  fi

  if [ 0 -ne $? ]; then
    echo "execute command: make ${VERBOSE} -j${THREAD_NUM} && make install failed."
    return 1
  fi
  echo "Metadef build success!"
}

main() {
  cd "${BASEPATH}"
  checkopts "$@"

  if [ "X$ENABLE_METADEF_UT" != "Xon" ]; then
    ENABLE_METADEF_UT=on
  fi

  g++ -v
  mk_dir ${OUTPUT_PATH}
  echo "---------------- Metadef llt build start ----------------"
  build_metadef || { echo "Metadef llt build failed, please check the make output above for the root cause."; exit 1; }
  echo "---------------- Metadef llt build finished ----------------"

  if [[ "X$ENABLE_METADEF_UT" = "Xon" || "X$ENABLE_METADEF_COV" = "Xon" ]]; then
    export ASAN_OPTIONS=detect_container_overflow=0
    ctest --verbose -j ${THREAD_NUM} -L ut --test-dir ${BUILD_PATH} --no-tests=error \
          --output-log ${BUILD_PATH}/ctest_ut.log
    if [[ "$?" -ne 0 ]]; then
      echo "!!! UT FAILED, PLEASE CHECK YOUR CHANGES !!!"
      echo -e "\033[31m${RUN_TEST_CASE}\033[0m"
      exit 1
    fi
    unset ASAN_OPTIONS

    if [[ "X$ENABLE_METADEF_COV" = "Xon" ]]; then
      echo "Generating coverage statistics, please wait..."
      cd "${BASEPATH}"
      source "${BASEPATH}/scripts/support_multiple_versions_of_lcov.sh"
      local lcov_flags
      lcov_flags=$(add_lcov_ops_by_major_version 2 "--ignore-errors empty") || return 1
      local -a lcov_args=()
      if [[ -n "$lcov_flags" ]]; then
        read -r -a lcov_args <<< "$lcov_flags"
      fi
      rm -rf "${BASEPATH}/cov"
      mk_dir "${BASEPATH}/cov"
      lcov -c \
        -d ${BUILD_RELATIVE_PATH}/base/CMakeFiles/metadef.dir \
        -d ${BUILD_RELATIVE_PATH}/base/CMakeFiles/opp_registry.dir \
        -d ${BUILD_RELATIVE_PATH}/base/CMakeFiles/tilingdata_base.dir \
        -d ${BUILD_RELATIVE_PATH}/base/CMakeFiles/exe_graph.dir \
        -d ${BUILD_RELATIVE_PATH}/base/CMakeFiles/rt2_registry_objects.dir \
        -o cov/tmp.info "${lcov_args[@]}"
      lcov -r cov/tmp.info '/usr/*' -o cov/coverage.info
      genhtml cov/coverage.info -o cov/html
    fi
  fi

  echo "---------------- Metadef llt finished ----------------"
}

main "$@"
