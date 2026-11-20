#pragma once
#include <vector>

std::vector<double> matmul(const std::vector<double> &A, const std::vector<double> &B, int n);

std::vector<double> matmulIKJ(
    const std::vector<double> &A,
    const std::vector<double> &B,
    int n);

// cộng dồn vào C; bên gọi reset C nếu muốn tính từ 0.
void matmulIJKInto(
    const std::vector<double> &A,
    const std::vector<double> &B,
    std::vector<double> &C,
    int n);

// cộng dồn vào C; bên gọi reset C nếu muốn tính từ 0.
void matmulIKJInto(
    const std::vector<double> &A,
    const std::vector<double> &B,
    std::vector<double> &C,
    int n);
