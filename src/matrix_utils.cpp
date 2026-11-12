#include "matrix_utils.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

bool matrixEqual(const std::vector<double> &A, const std::vector<double> &B, double absTol, double relTol)
{
    if (A.size() != B.size())
    {
        return false;
    }

    for (std::size_t i = 0; i < A.size(); i++)
    {
        double a = A[i];
        double b = B[i];

        if (!std::isfinite(a) || !std::isfinite(b))
        {
            return false;
        }
        double tolerance = absTol + relTol * std::max(std::abs(a), std::abs(b));

        if (std::abs(a - b) > tolerance)
        {
            return false;
        }
    }
    return true;
}