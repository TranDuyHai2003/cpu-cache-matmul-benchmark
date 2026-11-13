#include "matmul.hpp"
#include "matrix_utils.hpp"
#include <algorithm>
#include <iostream>
#include <vector>

static int failures = 0;

void check(bool ok, const char *name)
{
    if (!ok)
    {
        std::cout << "[FAIL] " << name << "\n";
        failures++;
    }
    else
    {
        std::cout << "[PASS] " << name << "\n";
    }
}

int main()
{
    const int n = 2;
    std::vector<double> A = {1, 2, 3, 4};
    std::vector<double> B = {5, 6, 7, 8};
    std::vector<double> expected = {19, 22, 43, 50};

    // --- 2 hàm trả về ma trận mới ---
    check(matrixEqual(matmul(A, B, n), expected), "matmul");
    check(matrixEqual(matmulIKJ(A, B, n), expected), "matmulIKJ");
    // --- 2 hàm Into: C += A*B ---
    std::vector<double> C(n * n, 0.0);

    matmulIJKInto(A, B, C, n);

    check(matrixEqual(C, expected), "matmulIJKInto");

    std::fill(C.begin(), C.end(), 0.0);

    matmulIKJInto(A, B, C, n);

    check(matrixEqual(C, expected), "matmulIKJInto");

    std::vector<double> expectedAcc = {20, 23, 44, 51};

    std::fill(C.begin(), C.end(), 1.0);

    matmulIJKInto(A, B, C, n);

    check(matrixEqual(C, expectedAcc), "matmulIJKInto accumulates");

    std::fill(C.begin(), C.end(), 1.0);

    matmulIKJInto(A, B, C, n);

    check(matrixEqual(C, expectedAcc), "matmulIKJInto accumulates");

    if (failures == 0)
    {
        std::cout << "All tests PASSED\n";
        return 0;
    }
    else
    {
        std::cout << "Failures: " << failures << "\n";
        return 1;
    }
}
