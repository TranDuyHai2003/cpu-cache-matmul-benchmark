#include "matmul.hpp"
#include "matrix_utils.hpp"
#include "benchmark.hpp"
#include "csv.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

bool runCorrectnessTests()
{
    bool allPassed = true;

    // Test 1
    std::vector<double> A = {1, 2, 3, 4};
    std::vector<double> B = {5, 6, 7, 8};
    std::vector<double> expected = {19, 22, 43, 50};

    auto C1 = matmul(A, B, 2);
    auto C2 = matmulIKJ(A, B, 2);

    bool passed = matrixEqual(C1, expected) && matrixEqual(C2, expected);

    std::cout << "Test 1 - Known result "
              << (passed ? "PASS" : "FAIL") << "\n";

    // Test 2
    A = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<double> I = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    C1 = matmul(A, I, 3);
    C2 = matmulIKJ(A, I, 3);

    bool passed2 = matrixEqual(C1, A) && matrixEqual(C2, A);

    std::cout << "Test 2 - Identity: "
              << (passed2 ? "PASS" : "FAIL") << "\n";

    // Test 3
    A = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<double> zero(9, 0.0);

    C1 = matmul(A, zero, 3);
    C2 = matmulIKJ(A, zero, 3);

    bool passed3 = matrixEqual(C1, zero) && matrixEqual(C2, zero);

    std::cout << "Test 3 - Zero: "
              << (passed3 ? "PASS" : "FAIL") << "\n";

    allPassed = passed && passed2 && passed3;

    return allPassed;
}

int main()
{
    if (!runCorrectnessTests())
    {
        std::cout << "Correctness tests FAILED\n";
        return 1;
    }
    std::cout << "All correctness tests PASSED\n";

    int n;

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

    ijkResults.reserve(4);
    ikjResults.reserve(4);

    std::cout << std::fixed << std::setprecision(3);

    for (int trial = 0; trial < 4; trial++)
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

    double ijkMedian = (ijkResults[1] + ijkResults[2]) / 2.0;
    double ikjMedian = (ikjResults[1] + ikjResults[2]) / 2.0;

    if (ikjMedian > 0.0)
    {
        saveCsv(n, ijkMedian, ikjMedian);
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