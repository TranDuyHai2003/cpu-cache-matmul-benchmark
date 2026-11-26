cmake_minimum_required(VERSION 3.16)
project(cpu-cache-matmul-benchmark LANGUAGES CXX)

enable_testing()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(matmul_core STATIC src/matmul.cpp src/matrix_utils.cpp)
target_include_directories(matmul_core PUBLIC src)
target_compile_options(matmul_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(test_matmul tests/test_matmul.cpp)
target_link_libraries(test_matmul PRIVATE matmul_core)
target_compile_options(test_matmul PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME matmul_tests COMMAND test_matmul)

add_executable(cpu_bench src/matmul_main.cpp src/benchmark.cpp src/csv.cpp)
target_link_libraries(cpu_bench PRIVATE matmul_core)
target_compile_options(cpu_bench PRIVATE -Wall -Wextra -Wpedantic)

string(TOUPPER "${CMAKE_BUILD_TYPE}" BENCH_BT_UPPER)
target_compile_definitions(cpu_bench PRIVATE
    BENCH_BUILD_TYPE="${CMAKE_BUILD_TYPE}"
    BENCH_CXX_FLAGS="${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_${BENCH_BT_UPPER}}"
)

add_executable(cache_bench src/main.cpp)
target_compile_options(cache_bench PRIVATE -Wall -Wextra -Wpedantic)

add_executable(stride_bench src/stride_bench.cpp)
target_compile_options(stride_bench PRIVATE -Wall -Wextra -Wpedantic)

add_executable(latency_bench src/latency_bench.cpp)
target_compile_options(latency_bench PRIVATE -Wall -Wextra -Wpedantic)
