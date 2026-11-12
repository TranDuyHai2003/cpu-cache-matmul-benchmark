#include "matmul.hpp"
#include "matrix_utils.hpp"
#include <algorithm> // std::fill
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
    // TODO 1: in "[PASS] " + name hoặc "[FAIL] " + name, rồi xuống dòng
    // TODO 2: nếu !ok thì tăng failures thêm 1
}

int main()
{
    const int n = 2;
    std::vector<double> A = {1, 2, 3, 4};
    std::vector<double> B = {5, 6, 7, 8};
    std::vector<double> expected = {19, 22, 43, 50};

    // --- 2 hàm trả về ma trận mới ---
    check(matrixEqual(matmul(A, B, n), expected), "matmul"); // mẫu
    // TODO 3: check tương tự cho matmulIKJ
    check(matrixEqual(matmulIKJ(A, B, n), expected), "matmulIKJ");
    // --- 2 hàm Into: C += A*B ---
    std::vector<double> C(n * n, 0.0);
    matmulIJKInto(A, B, C, n);
    // TODO 4: check C với expected, tên "matmulIJKInto"
    check(matrixEqual(C, expected), "matmulIJKInto");
    // TODO 5: reset C về 0   (gợi ý: std::fill(C.begin(), C.end(), 0.0);)
    std::fill(C.begin(), C.end(), 0.0);
    // TODO 6: gọi matmulIKJInto rồi check, tên "matmulIKJInto"
    matmulIKJInto(A, B, C, n);
    check(matrixEqual(C, expected), "matmulIKJInto");
    // TODO 7: nếu failures == 0 thì in "All tests PASSED" và return 0
    //         ngược lại in số test FAIL và return 1
    if (failures == 0)
    {
        std::cout << "All test PASSED\n";
        return 0;
    }
    else
    {
        std::cout << "Failures:" << failures << "\n";
        return 1;
    }
}
