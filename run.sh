#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"   # luôn chạy từ thư mục gốc dự án (CSV ghi vào results/)

BUILD_DIR="build/release"
MODE="${1:-matmul}"

# 1. Chọn executable theo mode (kiểm tra TRƯỚC khi build: fail fast)
if [ "$MODE" = "cache" ]; then
    BIN="$BUILD_DIR/cache_bench"
elif [ "$MODE" = "matmul" ]; then
    BIN="$BUILD_DIR/cpu_bench"          
else
    echo "Usage: ./run.sh [cache|matmul] [N]"
    exit 1
fi

# 2. Configure + build bằng CMake Release (mọi cờ nằm trong CMakeLists.txt)
cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR"

# 3. Chạy: có N thì đưa qua stdin, không có thì chạy tương tác
if [ "$#" -ge 2 ]; then
    printf '%s\n' "$2" | "$BIN"
else
    "$BIN"
fi
