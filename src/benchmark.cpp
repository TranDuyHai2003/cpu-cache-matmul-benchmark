#include "benchmark.hpp"
#include "matmul.hpp"
#include <chrono>
#include <numeric>
#include <algorithm>

volatile double benchmarkSink = 0.0;

double benchMarkIJK(const std::vector<double> &A, const std::vector<double> &B, int n)
{
    std::vector<double> C(n * n, 0.0);
    std::vector<double> times;
    times.reserve(11);
    for (int i = 0; i < 2; i++)
    {
        std::fill(C.begin(), C.end(), 0.0);
        matmulIJKInto(A, B, C, n);
        benchmarkSink = std::accumulate(C.begin(), C.end(), 0.0);
    }
    for (int i = 0; i < 11; i++)
    {
        std::fill(C.begin(), C.end(), 0.0);

        auto start = std::chrono::steady_clock::now();

        matmulIJKInto(A, B, C, n);

        auto end = std::chrono::steady_clock::now();

        benchmarkSink = std::accumulate(C.begin(), C.end(), 0.0);

        double Ms =
            std::chrono::duration<double, std::milli>(
                end - start)
                .count();
        times.push_back(Ms);
    }

    std::sort(times.begin(), times.end());

    return times[5];
}

double benchMarkIKJ(const std::vector<double> &A, const std::vector<double> &B, int n)
{
    std::vector<double> C(n * n, 0.0);
    std::vector<double> times;
    times.reserve(11);
    for (int i = 0; i < 2; i++)
    {
        std::fill(C.begin(), C.end(), 0.0);
        matmulIKJInto(A, B, C, n);
        benchmarkSink = std::accumulate(C.begin(), C.end(), 0.0);
    }
    for (int i = 0; i < 11; i++)
    {
        std::fill(C.begin(), C.end(), 0.0);

        auto start = std::chrono::steady_clock::now();

        matmulIKJInto(A, B, C, n);

        auto end = std::chrono::steady_clock::now();

        benchmarkSink = std::accumulate(C.begin(), C.end(), 0.0);
        double Ms = std::chrono::duration<double, std::milli>(end - start).count();
        times.push_back(Ms);
    }

    std::sort(times.begin(), times.end());

    return times[5];
}