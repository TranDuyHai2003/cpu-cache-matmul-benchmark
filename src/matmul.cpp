#include <vector>
#include "matmul.hpp"

std::vector<double> matmul(const std::vector<double> &A, const std::vector<double> &B, int n)
{
    std::vector<double> C(n * n, 0.0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            for (int k = 0; k < n; k++)
            {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
    return C;
}

std::vector<double> matmulIKJ(
    const std::vector<double> &A,
    const std::vector<double> &B,
    int n)
{
    std::vector<double> C(n * n, 0.0);

    for (int i = 0; i < n; i++)
    {
        for (int k = 0; k < n; k++)
        {
            for (int j = 0; j < n; j++)
            {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }

    return C;
}

void matmulIJKInto(
    const std::vector<double> &A,
    const std::vector<double> &B,
    std::vector<double> &C,
    int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            for (int k = 0; k < n; k++)
            {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void matmulIKJInto(
    const std::vector<double> &A,
    const std::vector<double> &B,
    std::vector<double> &C,
    int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int k = 0; k < n; k++)
        {
            for (int j = 0; j < n; j++)
            {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}