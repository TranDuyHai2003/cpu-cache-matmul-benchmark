#include "matmul.hpp"
#include "matrix_utils.hpp"
#include <algorithm>
#include <iostream>
#include <vector>
#include <string>

static int failures = 0;

void check(bool ok, const std::string &name)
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

void checkAllMatmul(const std::vector<double> &A,
                    const std::vector<double> &B,
                    const std::vector<double> &expected,
                    int n,
                    const std::string &label)
{
    const std::size_t size = static_cast<std::size_t>(n) * n;

    // 0. Dữ liệu test hợp lệ
    bool validInput = A.size() == size && B.size() == size && expected.size() == size;
    check(validInput, label + " / input size");
    if (!validInput)
        return; // dữ liệu sai thì không chạy tiếp (tránh đọc ngoài biên)
    check(matrixEqual(matmul(A, B, n), expected), label + " / matmul");
    check(matrixEqual(matmulIKJ(A, B, n), expected), label + " / matmulIKJ");

    std::vector<double> C(size, 0.0);
    matmulIJKInto(A, B, C, n);

    check(matrixEqual(C, expected), label + " / matmulIJKInto");

    std::fill(C.begin(), C.end(), 0.0);

    matmulIKJInto(A, B, C, n);

    check(matrixEqual(C, expected), label + " / matmulIKJInto");

    std::vector<double> expectedAcc = expected;
    for (double &x : expectedAcc)
    {
        x += 1.0;
    }

    std::fill(C.begin(), C.end(), 1.0);

    matmulIJKInto(A, B, C, n);

    check(matrixEqual(C, expectedAcc), label + " / matmulIJKInto accumulates");

    std::fill(C.begin(), C.end(), 1.0);

    matmulIKJInto(A, B, C, n);

    check(matrixEqual(C, expectedAcc), label + " / matmulIKJInto accumulates");
}

int main()
{
    checkAllMatmul({1, 2, 3, 4}, {5, 6, 7, 8}, {19, 22, 43, 50}, 2, "2x2");
    checkAllMatmul({1, 2, 3, 4, 5, 6, 7, 8, 9}, {1, 0, 0, 0, 1, 0, 0, 0, 1}, {1, 2, 3, 4, 5, 6, 7, 8, 9}, 3, "identity 3x3");
    checkAllMatmul({1, 2, 3, 4, 5, 6, 7, 8, 9}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, 3, "zero 3x3");
    checkAllMatmul({1, 2, 3, 4, 5, 6, 7, 8, 9}, {9, 8, 7, 6, 5, 4, 3, 2, 1}, {30, 24, 18, 84, 69, 54, 138, 114, 90}, 3, "3x3");
    checkAllMatmul({3}, {4}, {12}, 1, "1x1");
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
