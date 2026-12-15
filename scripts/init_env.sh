#!/bin/bash
# -----------------------------------------------------------------------------------------------------------
# Copyright (c) 2026 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# -----------------------------------------------------------------------------------------------------------

set -e

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

CHIP_TYPE="910b"
INSTALL_OPS=false
INSTALL_PATH="${INSTALL_PATH:-/usr/local/Ascend}"
WGET_OPTS=()

log_info()  { echo -e "${GREEN}[INFO]${NC} $1"; }
log_warn()  { echo -e "${YELLOW}[WARN]${NC} $1"; }
log_error() { echo -e "${RED}[ERROR]${NC} $1" >&2; }

check_command() { command -v "$1" &>/dev/null; }

get_arch() {
    local arch
    arch=$(uname -m) || return 1
    case $arch in
        x86_64) echo "x86_64" ;;
        aarch64) echo "aarch64" ;;
        *) log_error "Unsupported architecture: $arch"; return 1 ;;
    esac
}

get_cann_url() {
    local base_url="https://ascend.devcloud.huaweicloud.com/artifactory/cann-run-mirror/software/master"
    local latest_dir
    latest_dir=$(wget -q "${WGET_OPTS[@]}" -O - "$base_url/" | \
                        grep -Eo '>[0-9]{17,}/<' | \
                        tr -d '></' | \
                        sort -r | \
                        head -n 1)
    if [[ -z "$latest_dir" ]]; then
        log_error "Get cann url failed."
        return 1
    fi
    log_info "CANN timestamp: ${latest_dir}" >&2
    echo "${base_url}/${latest_dir}"
}

download_package() {
    local url="$1" destination="$2" temporary
    temporary=$(mktemp "${destination}.part.XXXXXX") || return 1
    if wget -q --show-progress "${WGET_OPTS[@]}" -O "$temporary" "$url" &&
       mv -f -- "$temporary" "$destination"; then
        return 0
    fi
    rm -f -- "$temporary"
    return 1
}

install_cann() {
    log_info "Start CANN installation..."

    local arch
    arch=$(get_arch) || return 1
    local cann_url
    cann_url=$(get_cann_url) || return 1

    CANN_VERSION=$(wget -q "${WGET_OPTS[@]}" -O - "${cann_url}/" | \
                    grep -Eo "Ascend-cann-toolkit_[^_]+_linux-${arch}\.run" | \
                    head -n 1 | \
                    sed -E "s/Ascend-cann-toolkit_([^_]+)_linux-.*/\1/")
    if [[ -z "$CANN_VERSION" ]]; then
        log_error "Failed to get CANN version from ${cann_url}"
        return 1
    fi
    log_info "CANN version: ${CANN_VERSION}"

    local orig_dir="$PWD"
    local download_dir
    download_dir=$(mktemp -d) || { log_error "Failed to create temp download dir"; return 1; }
    chmod 700 "$download_dir"
    trap 'cd "$orig_dir" >/dev/null 2>&1 || true; rm -rf -- "$download_dir"' RETURN
    cd "$download_dir"

    local toolkit_pkg="Ascend-cann-toolkit_${CANN_VERSION}_linux-${arch}.run"
    local ops_pkg="Ascend-cann-${CHIP_TYPE}-ops_${CANN_VERSION}_linux-${arch}.run"
    local toolkit_url="${cann_url}/${toolkit_pkg}"
    local ops_url="${cann_url}/${ops_pkg}"

    log_info "Downloading CANN toolkit (${arch})..."
    log_info "URL: $toolkit_url"
    download_package "$toolkit_url" "$toolkit_pkg" || {
        log_error "Failed to download toolkit"
        return 1
    }

    if [ "$INSTALL_OPS" = true ]; then
        log_info "Downloading CANN ops (${CHIP_TYPE}, ${arch})..."
        log_info "URL: $ops_url"
        download_package "$ops_url" "$ops_pkg" || {
            log_error "Failed to download ops"
            return 1
        }
    fi

    log_info "Installing CANN toolkit..."
    chmod +x "$toolkit_pkg"
    ./$toolkit_pkg --full --quiet --install-path="$INSTALL_PATH" || {
        log_error "Failed to install toolkit"
        return 1
    }

    if [ "$INSTALL_OPS" = true ]; then
        log_info "Installing CANN ops..."
        chmod +x "$ops_pkg"
        ./$ops_pkg --install --quiet --install-path="$INSTALL_PATH" || {
            log_warn "Ops installation may have issues (this can be normal on non-NPU systems)"
        }
    fi

    log_info "CANN installation completed"
}

install_system_deps() {
    log_info "Checking system dependencies..."

    if check_command apt-get; then
        apt-get update 2>/dev/null || log_warn "apt-get update had errors (continuing)"
        local pkgs=""
        check_command curl || pkgs="$pkgs curl"
        check_command wget || pkgs="$pkgs wget"
        check_command git || pkgs="$pkgs git"
        check_command cmake || pkgs="$pkgs cmake"
        check_command make || pkgs="$pkgs make"
        check_command g++ || pkgs="$pkgs g++"
        check_command ccache || pkgs="$pkgs ccache"
        check_command sshd || check_command ssh || pkgs="$pkgs openssh-server"

        if [ -n "$pkgs" ]; then
            log_info "Installing:$pkgs"
            apt-get install -y $pkgs 2>/dev/null || log_warn "Some packages may have failed"
        fi
    elif check_command yum; then
        local pkgs=""
        check_command curl || pkgs="$pkgs curl"
        check_command wget || pkgs="$pkgs wget"
        check_command git || pkgs="$pkgs git"
        check_command cmake || pkgs="$pkgs cmake"
        check_command make || pkgs="$pkgs make"
        check_command g++ || pkgs="$pkgs gcc-c++"
        check_command sshd || check_command ssh || pkgs="$pkgs openssh-server"

        if [ -n "$pkgs" ]; then
            log_info "Installing:$pkgs"
            yum install -y $pkgs 2>/dev/null || log_warn "Some packages may have failed"
        fi
    fi

    log_info "cmake: $(cmake --version 2>&1 | head -1)"
    log_info "g++: $(g++ --version 2>&1 | head -1)"
    check_command ccache && log_info "ccache: available" || log_warn "ccache: not installed"
    check_command sshd && log_info "sshd: available" || log_warn "sshd: not installed"

    # Fix libz.so.1 issue
    log_info "Checking and fixing libz.so.1."
    if check_command apt-get; then
        apt-get install --reinstall zlib1g -y >/dev/null 2>&1 || log_warn "Failed to reinstall zlib1g"
    elif check_command yum; then
        yum reinstall zlib -y >/dev/null 2>&1 || log_warn "Failed to reinstall zlib"
    fi

    # Start SSH service if available
    log_info "Checking SSH service status..."
    if check_command sshd; then
        # Check if SSH is already running
        if ! pgrep -x "sshd" > /dev/null; then
            log_info "Starting SSH service..."
            if check_command service; then
                service ssh start 2>/dev/null || service sshd start 2>/dev/null || log_warn "Failed to start SSH service"
            elif check_command systemctl; then
                systemctl start ssh 2>/dev/null || systemctl start sshd 2>/dev/null || log_warn "Failed to start SSH service"
            elif [ -f /etc/init.d/ssh ]; then
                /etc/init.d/ssh start 2>/dev/null || log_warn "Failed to start SSH service"
            elif [ -f /etc/init.d/sshd ]; then
                /etc/init.d/sshd start 2>/dev/null || log_warn "Failed to start SSH service"
            else
                # Direct start sshd
                sshd 2>/dev/null || log_warn "Failed to start SSH service"
            fi
        else
            log_info "SSH service is already running"
        fi
    fi
}

show_help() {
    echo "Usage: $0 [OPTIONS]"
    echo ""
    echo "development environment setup script"
    echo ""
    echo "Options:"
    echo "  --chip-type TYPE         Chip type: 910b, 950, A3 (default: Not install ops)"
    echo "  --install-path PATH      Installation path (default: ${INSTALL_PATH})"
    echo "  --skip-cann              Skip CANN installation (default: Install cann)"
    echo "  --no-check-certificate   Skip TLS certificate verification when downloading packages."
    echo "                           WARNING: disables HTTPS certificate checks, exposing the"
    echo "                           download to man-in-the-middle tampering and arbitrary code"
    echo "                           execution. Off by default; use only if your environment"
    echo "                           cannot pass certificate verification."
    echo "  --help                   Show this help"
    echo ""
    echo "Examples:"
    echo "  $0                       # Install with defaults"
    echo "  $0 --skip-cann           # Skip CANN, install only deps"
    echo "  $0 --chip-type 910b      # Use 910b ops package"
    echo ""
}

require_option_value() {
    local opt="$1"
    local argc="$2"
    local val="${3:-}"
    if [[ "$argc" -lt 2 || -z "$val" || "$val" == -* ]]; then
        log_error "Option ${opt} requires a non-empty value."
        show_help >&2
        exit 1
    fi
}

main() {
    local INSTALL_CANN=true

    while [[ $# -gt 0 ]]; do
        case $1 in
            --chip-type)
                require_option_value "$1" "$#" "${2:-}"
                CHIP_TYPE="$2"
                INSTALL_OPS=true
                shift 2
                ;;
            --install-path)
                require_option_value "$1" "$#" "${2:-}"
                INSTALL_PATH="$2"
                shift 2
                ;;
            --skip-cann)
                INSTALL_CANN=false
                shift
                ;;
            --no-check-certificate)
                WGET_OPTS+=(--no-check-certificate)
                shift
                ;;
            --help|-h)
                show_help
                exit 0
                ;;
            *)
                log_warn "Unknown option: $1"
                shift
                ;;
        esac
    done

    echo ""
    echo "=================================="
    echo "  Development Environment Setup"
    echo "=================================="
    echo ""
    echo "Configuration:"
    echo "  CANN Version:  ${CANN_VERSION:-auto-detect}"
    echo "  Chip Type:     ${CHIP_TYPE}"
    echo "  Install cann:  ${INSTALL_CANN}"
    echo "  Install ops:   ${INSTALL_OPS}"
    echo "  Install Path:  ${INSTALL_PATH}"
    echo "  TLS verify:    $([ ${#WGET_OPTS[@]} -eq 0 ] && echo enabled || echo "disabled (--no-check-certificate)")"
    echo ""

    local work_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    cd "$work_dir"
    log_info "Working directory: $work_dir"

    install_system_deps

    if [ "$INSTALL_CANN" = false ]; then
        log_info "Skipping CANN installation (--skip-cann)"
    else
        install_cann
    fi

    echo ""
    log_info "=========================================="
    log_info "  Development environment ready!"
    log_info "=========================================="
    echo ""
    if [ "$INSTALL_CANN" = true ]; then
        echo "Next step:"
        echo "  source ${INSTALL_PATH}/cann/set_env.sh     # Set the environment variables"
        echo ""
    fi
}

main "$@"
