#!/usr/bin/env bash
set -euo pipefail

# определяем пакетный менеджер и ставим зависимости
if command -v apt-get >/dev/null 2>&1; then
    apt-get update
    apt-get install -y cmake ninja-build g++ pkg-config \
        qt6-base-dev qt6-svg-dev libzip-dev
elif command -v dnf >/dev/null 2>&1; then
    dnf install -y cmake ninja-build gcc-c++ pkgconf-pkg-config \
        qt6-qtbase-devel qt6-qtsvg-devel libzip-devel
elif command -v pacman >/dev/null 2>&1; then
    pacman -Sy --noconfirm cmake ninja gcc pkgconf \
        qt6-base qt6-svg libzip
else
    echo "unknown package manager" >&2
    exit 1
fi