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

## 10. Cache Experiments

Two standalone micro-benchmarks explain *why* loop order matters: how data moves in cache lines, and how expensive each level of the memory hierarchy is.

| Program | Question | Correctness check |
|---|---|---|
| `stride_bench` | How does access stride change the cost per element? | sum of all elements must equal `n` exactly |
| `latency_bench` | What is the latency of L1 / L2 / L3 / RAM, with 4 KB vs 2 MB pages? | the random cycle (Sattolo) must visit all `n` slots |

Reproduce (Release build, 5 program runs each, about 6.5 minutes):

```bash
./scripts/run_cache_experiments.sh 5
```

This writes `results/stride_results.csv` (`run,stride,ns_1acc,ns_4acc`) and `results/latency_results.csv` (`run,size_kb,ns_4k,ns_2m`).
Each row is already the median of 5 repetitions inside one program run; the tables below report the median across the 5 runs.
Data in the repository: 2026-12-03, GCC 13.3.0, `-O3 -DNDEBUG`, THP mode `madvise`.

### 10.1 Stride: cache lines and the dependency chain

`stride_bench` reads every element of a 64 MB `double` array exactly once; only the order changes (jumping by `stride` elements).
`ns_1acc` uses one accumulator, `ns_4acc` uses four independent accumulators.

| Stride | 1 acc (ns/elem) | 4 acc (ns/elem) | 1 acc / 4 acc |
| -----: | --------------: | --------------: | ------------: |
| 1      | 1.04 | 0.54 | 1.92× |
| 2      | 1.09 | 0.91 | 1.17× |
| 4      | 1.61 | 1.57 | 1.00× |
| 8      | 4.14 | 3.76 | 1.03× |
| 16     | 6.96 | 6.63 | 1.03× |
| 32     | 6.66 | 6.59 | 1.01× |
| 64     | 7.02 | 7.13 | 0.99× |
| 128    | 7.51 | 7.51 | 1.00× |

- At stride 1, one accumulator is limited by the chain of dependent floating-point additions (about 1 ns each); four accumulators break the chain and run 1.9× faster.
- From stride 4 on, extra accumulators no longer help: memory, not the addition chain, is the bottleneck. At stride 8 (8 × 8 B = 64 B, one cache line) every element needs its own line.
- From stride 16 (128 B) the cost stays roughly flat (6.7 to 7.5 ns). Hypothesis, not verified: the adjacent-line prefetcher fetches lines in 128 B pairs.

### 10.2 Latency: pointer chasing, 4 KB vs 2 MB pages

`latency_bench` follows a random single cycle (`i = next[i]`), so every load depends on the previous one and the prefetcher cannot guess the next address.
Each size is measured on two copies of the same cycle: one region with `madvise(MADV_NOHUGEPAGE)` (4 KB pages) and one with `madvise(MADV_HUGEPAGE)` (2 MB pages).
Evidence that huge pages were granted: `thp_fault_alloc` in `/proc/vmstat` increased by exactly the expected 70 pages during one run.

| Working set | 4 KB pages (ns/hop) | 2 MB pages (ns/hop) | 4 KB / 2 MB | Runs where 4 KB slower |
| ----------: | ------------------: | ------------------: | ----------: | :--------------------: |
| 16 KB    |   1.14 |   1.14 | 1.01× | 5/5 |
| 32 KB    |   1.13 |   1.14 | 1.00× | 1/5 |
| 64 KB    |   1.76 |   1.78 | 1.00× | 2/5 |
| 128 KB   |   2.49 |   2.56 | 0.98× | 2/5 |
| 256 KB   |   2.85 |   2.96 | 1.00× | 2/5 |
| 512 KB   |   3.82 |   3.10 | 1.26× | 5/5 |
| 1 MB     |   4.75 |   3.16 | 1.44× | 5/5 |
| 2 MB     |   8.77 |   7.23 | 1.22× | 5/5 |
| 4 MB     |  12.84 |   9.87 | 1.20× | 5/5 |
| 8 MB     |  31.62 |  28.45 | 1.51× | 4/5 |
| 16 MB    |  75.96 |  64.35 | 1.15× | 5/5 |
| 32 MB    |  98.57 |  91.16 | 1.07× | 5/5 |
| 64 MB    | 110.95 | 104.63 | 1.06× | 5/5 |

The ratio column is the median of per-run ratios (both page sizes are measured back to back in the same run), so it can differ from dividing the two median columns.

- **Hierarchy:** about 1.1 ns while the working set fits in L1d (48 KB), 2.5 to 4.8 ns in L2 (1.25 MB), and about 100 ns once it exceeds L3 (12 MB).
- **Cost model:** time per hop ≈ address translation (TLB) + data access (cache/RAM). Page size only changes the first term.
- **Up to 256 KB:** no effect. With 4 KB pages the L1 DTLB (about 64 entries) already covers 256 KB; median differences are below 0.1 ns and mostly change sign between runs.
- **512 KB to 1 MB:** 2 MB pages are 1.26 to 1.44× faster, the largest relative effect. With 4 KB pages each hop misses the L1 DTLB and pays an STLB lookup (measured gap 0.8 to 1.5 ns), which is large next to an L2 hit (about 3 ns). With 2 MB pages, latency stays flat at the L2 level.
- **16 MB and above:** 4 KB pages exceed the STLB reach (about 2048 × 4 KB = 8 MB) and need page walks. The absolute gap is the largest (about 6 to 10 ns), but the relative gain is only 1.06 to 1.15× because RAM latency dominates.
- **8 MB** is the noisiest size (4 KB column ranges from 27 to 53 ns across runs); its 1.51× is not a stable result.
- TLB entry counts are approximate values for this CPU family, used for reasoning only; they were not measured.

## 11. Limitations & Future Work

- Benchmarks were conducted on one machine (one CPU architecture, one compiler).
- Timing noise is visible: at N = 64 the per-run speedup ranges from 1.81× to 1.99×; background processes and CPU frequency scaling contribute.
- Only three matrix sizes were evaluated (N ≤ 256).
- Input matrices use deterministic, patterned values.
- Cache misses are not measured directly with hardware performance counters.

Done: compiler auto-vectorization analysis (`-fopt-info-vec`); cache-line, latency and page-size experiments (Section 10).

Future work: cache-blocked matrix multiplication, profiling with Linux `perf`, hand-written SIMD intrinsics, and parallel implementations.

## 12. Technologies

C++17 · GCC · CMake · CTest · AddressSanitizer / UBSan · STL · CPU Cache Locality · Performance Benchmarking · Bash · Python · Matplotlib
