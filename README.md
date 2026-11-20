# CPU Cache Locality & Matrix Multiplication Benchmark

A C++17 performance engineering project investigating how memory access patterns and loop ordering affect CPU performance in dense matrix multiplication.

## 1. Overview

This project compares two implementations of naive matrix multiplication:

- **IJK:** Loop order `i → j → k`
- **IKJ:** Loop order `i → k → j`

Both algorithms have $O(N^3)$ time complexity, but exhibit different memory access patterns when processing row-major matrices.

The goal is to evaluate their relative performance while maintaining numerical correctness.

## 2. Experimental Environment

| Component           | Specification        |
| ------------------- | -------------------- |
| CPU                 | Intel Core i5-11400H |
| CPU Cores / Threads | 6 / 12               |
| L1 Data Cache       | 288 KiB total        |
| L2 Cache            | 7.5 MiB total        |
| L3 Cache            | 12 MiB               |
| OS                  | Linux Mint 22.3      |
| Compiler            | GCC 13.3.0           |
| Language            | C++17                |
| Optimization        | `-O3 -DNDEBUG` (CMake Release) |
| Build system        | CMake ≥ 3.16         |

The implementations are single-threaded.

## 3. Implementation

Matrices are stored as contiguous `std::vector<double>` arrays in row-major order.

**IJK:** The innermost loop iterates over `k`, accessing elements of matrix B with a stride of N.

**IKJ:** The innermost loop iterates over `j`, accessing consecutive elements of B and C.

The IKJ access pattern is generally more favorable for spatial locality and CPU cache utilization.

## 4. Benchmark Methodology

- Two warm-up iterations per benchmark invocation.
- Eleven timed repetitions using `std::chrono::steady_clock`.
- Median of the eleven measurements.
- Four benchmark trials with alternating algorithm order.
- Final result calculated as the median of four trial medians.
- Output matrices preallocated before timing.
- Output buffers reset outside the timed region.
- Computed results consumed after timing to help prevent dead-code elimination.
- Each matrix size is benchmarked in 5 independent program runs; the reported value is the median across runs.
- Accepted matrix sizes: N from 1 to 256 (larger values are rejected).

Correctness is checked in two places:

- `tests/test_matmul.cpp` (unit tests, run with `ctest`): known results, identity and zero matrices, floating-point tolerance comparison.
- Before timing, `cpu_bench` verifies that IJK and IKJ produce matching results (within floating-point tolerance) and aborts otherwise.

## 5. Build & Test

Requirements: CMake ≥ 3.16, a C++17 compiler (tested with GCC 13.3.0).

### Release build (used for all reported results)

```bash
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
```

### AddressSanitizer + UndefinedBehaviorSanitizer build

Used to detect memory errors and undefined behavior. Not used for timing.

```bash
cmake -S . -B build/asan -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build/asan
ctest --test-dir build/asan --output-on-failure
```

| Flag | Purpose |
|---|---|
| `-fsanitize=address` | out-of-bounds access, use-after-free |
| `-fsanitize=undefined` | undefined behavior (signed overflow, division by zero, ...) |
| `-fno-omit-frame-pointer` | readable stack traces in sanitizer reports |

## 6. Running

Run from anywhere; the script switches to the project root first:

```bash
./run.sh matmul 64     # IJK vs IKJ benchmark, N = 64 (accepted: 1..256)
./run.sh cache 1000    # row-major vs column-major traversal demo
```

`run.sh` validates the mode before doing any work, then configures and builds the Release target with CMake, so every run uses the same flags as `CMakeLists.txt`.

Each `matmul` run appends one row to `results/matmul_results_v2.csv`:

```text
n,ijk_ms,ikj_ms,speedup,trials,build_type,cxx_flags,sanitizer,compiler,timestamp
```

The build metadata columns (`build_type`, `cxx_flags`, `sanitizer`, `compiler`) are embedded at compile time, so every row records the exact configuration that produced it.

To reproduce the reported dataset (5 runs per size):

```bash
for n in 64 128 256; do for r in 1 2 3 4 5; do ./run.sh matmul $n > /dev/null; done; done
```

## 7. Plotting

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install matplotlib
python3 scripts/plot_results.py
```

The script keeps only `Release` rows without a sanitizer, refuses to mix different compiler/flag configurations, and aggregates repeated runs per N with the median. It writes `results/execution_time_v2.png` and `results/speedup_v2.png`.

## 8. Results (V2: Release `-O3`, median of 5 runs)

| Matrix Size | IJK (ms) | IKJ (ms) | IKJ Speedup |
| ----------- | -------: | -------: | ----------: |
| 64          |    0.166 |    0.086 |       1.95× |
| 128         |    1.729 |    0.571 |       3.01× |
| 256         |   13.863 |    3.656 |       3.80× |

Raw data: `results/matmul_results_v2.csv`.

Speedup is computed per run as `IJK time / IKJ time` (both measured in the same process, interleaved), then the median across runs is reported.
Because each column's median may come from a different run, dividing the two time columns can differ slightly from the reported speedup.

### Execution Time

![IJK vs IKJ Execution Time](results/execution_time_v2.png)

### Speedup

![IKJ Speedup over IJK](results/speedup_v2.png)

## 9. V1 (`-O2`) vs V2 (`-O3`)

| N   | V1 speedup (`-O2`) | V2 speedup (`-O3`) |
| --- | -----------------: | -----------------: |
| 64  |              1.26× |              1.95× |
| 128 |              1.74× |              3.01× |
| 256 |              2.04× |              3.80× |

At N = 256, IJK time barely changed (15.11 ms → 13.86 ms) while IKJ time halved (7.39 ms → 3.66 ms).
With `-O3`, GCC auto-vectorizes the IKJ inner loop because it walks `B` and `C` contiguously along `j`; the IJK inner loop reads `B` with a stride of N and is not vectorized.
Evidence: `-fopt-info-vec` reports `matmul.cpp:31: loop vectorized using 16 byte vectors` (IKJ) and `matmul.cpp:13: not vectorized: not suitable for strided load` (IJK).

Caveat: V1 and V2 also differ in code structure and in the number of runs (V1: one run per size), so the speedup change is not attributed to `-O3` alone; the vectorization report above is the controlled evidence.
V1 data is kept in `results/matmul_results.csv`, `results/execution_time.png` and `results/speedup.png`.

## 10. Limitations & Future Work

- Benchmarks were conducted on one machine (one CPU architecture, one compiler).
- Timing noise is visible: at N = 64 the per-run speedup ranges from 1.81× to 1.99×; background processes and CPU frequency scaling contribute.
- Only three matrix sizes were evaluated (N ≤ 256).
- Input matrices use deterministic, patterned values.
- Cache misses are not measured directly with hardware performance counters.

Done: compiler auto-vectorization analysis (`-fopt-info-vec`).

Future work: cache-blocked matrix multiplication, profiling with Linux `perf`, hand-written SIMD intrinsics, and parallel implementations.

## 11. Technologies

C++17 · GCC · CMake · CTest · AddressSanitizer / UBSan · STL · CPU Cache Locality · Performance Benchmarking · Bash · Python · Matplotlib
