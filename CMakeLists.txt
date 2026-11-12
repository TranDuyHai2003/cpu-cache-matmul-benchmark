cmake_minimum_required(VERSION 3.16)
project(cpu-cache-matmul-benchmark LANGUAGES CXX)

enable_testing()


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(matmul_core STATIC src/matmul.cpp src/matrix_utils.cpp)
target_include_directories(matmul_core PUBLIC src)
target_compile_options(matmul_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(test_matmul tests/test_matmul.cpp)
add_test(NAME matmul_tests COMMAND test_matmul)
target_link_libraries(test_matmul PRIVATE matmul_core)
target_compile_options(test_matmul PRIVATE -Wall -Wextra -Wpedantic)

add_executable(cpu_bench src/matmul_main.cpp src/benchmark.cpp src/csv.cpp)
target_link_libraries(cpu_bench PRIVATE matmul_core)
target_compile_options(cpu_bench PRIVATE -Wall -Wextra -Wpedantic)

add_executable(cache_bench src/main.cpp)
target_compile_options(cache_bench PRIVATE -Wall -Wextra -Wpedantic)



