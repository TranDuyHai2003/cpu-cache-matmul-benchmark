#pragma once
// Thông tin build gắn cứng lúc compile. CMake truyền vào bằng -D; nếu không có thì dùng fallback.

#ifndef BENCH_BUILD_TYPE
#define BENCH_BUILD_TYPE "unknown"
#endif

#ifndef BENCH_CXX_FLAGS
#if defined(__OPTIMIZE__) // macro compiler tự đặt khi có -O1/-O2/-O3
#define BENCH_CXX_FLAGS "unknown (optimized)"
#else
#define BENCH_CXX_FLAGS "unknown (-O0)"
#endif
#endif

#if defined(__SANITIZE_ADDRESS__)
#define BENCH_SANITIZER "asan"
#else
#define BENCH_SANITIZER "none" // một chuỗi, ví dụ cho trường hợp không có sanitizer
#endif

#define BENCH_COMPILER "gcc " __VERSION__ // macro chứa phiên bản compiler
