#include "matmul.hpp"
#include "matrix_utils.hpp"
#include "benchmark.hpp"
#include "csv.hpp"
#include "build_info.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

int main()
{
    int n;
    std::cout << "Build: " << BENCH_BUILD_TYPE
              << " | flags: " << BENCH_CXX_FLAGS
              << " | sanitizer: " << BENCH_SANITIZER
              << " | compiler: " << BENCH_COMPILER << "\n";

    std::cout << "N = ";
    if (!(std::cin >> n) || n < 1 || n > 256)
    {
        std::cout << "Invalid input\n";
        return 1;
    }

    std::vector<double> A(n * n);
    std::vector<double> B(n * n);

    for (int i = 0; i < n * n; i++)
    {
        A[i] = (i % 7) + 1;
        B[i] = (i % 11) + 1;
    }

    std::vector<double> Cijk(n * n, 0.0);
    std::vector<double> Cikj(n * n, 0.0);

    matmulIJKInto(A, B, Cijk, n);
    matmulIKJInto(A, B, Cikj, n);

    std::vector<double> expected = matmul(A, B, n);

    bool passed = matrixEqual(Cijk, expected) && matrixEqual(Cikj, expected);

    std::cout << "Into functions match: "
              << std::boolalpha << passed << "\n";

    if (!passed)
    {
        return 1;
    }

    auto C1 = matmul(A, B, n);
    auto C2 = matmulIKJ(A, B, n);

    if (!matrixEqual(C1, C2))
    {
        std::cerr << "Results mismatch!\n";
        return 1;
    }

    std::cout << "Results match: true\n";

    std::vector<double> ijkResults;
    std::vector<double> ikjResults;
    constexpr int trials = 4;
    ijkResults.reserve(trials);
    ikjResults.reserve(trials);

    std::cout << std::fixed << std::setprecision(3);

    for (int trial = 0; trial < trials; trial++)
    {
        double ijkMs, ikjMs;

        if (trial % 2 == 0)
        {
            ijkMs = benchMarkIJK(A, B, n);
            ikjMs = benchMarkIKJ(A, B, n);
        }
        else
        {
            ikjMs = benchMarkIKJ(A, B, n);
            ijkMs = benchMarkIJK(A, B, n);
        }

        ijkResults.push_back(ijkMs);
        ikjResults.push_back(ikjMs);

        std::cout << "Trial " << trial + 1
                  << ": IJK " << ijkMs
                  << " ms | IKJ " << ikjMs
                  << " ms\n";
    }

    std::sort(ijkResults.begin(), ijkResults.end());
    std::sort(ikjResults.begin(), ikjResults.end());

    // median của 4 phần tử = TB phần tử [1] và [2]; đổi trials thì phải sửa
    double ijkMedian = (ijkResults[1] + ijkResults[2]) / 2.0;
    double ikjMedian = (ikjResults[1] + ikjResults[2]) / 2.0;

    if (ikjMedian > 0.0)
    {
        saveCsv(n, ijkMedian, ikjMedian, trials);
    }

    std::cout << "\nFinal IJK median: "
              << ijkMedian << " ms\n";

    std::cout << "Final IKJ median: "
              << ikjMedian << " ms\n";

    if (ikjMedian > 0.0)
    {
        std::cout << "Final speedup: "
                  << ijkMedian / ikjMedian
                  << "x\n";
    }
}