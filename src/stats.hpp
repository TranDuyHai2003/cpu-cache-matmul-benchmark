#pragma once
#include <vector>
#include <algorithm>
#include <cstddef>
// Median của các giá trị (nhận bản sao vì phải sort)
inline double medianOf(std::vector<double> v)
{
    std::sort(v.begin(), v.end());
    std::size_t count = v.size();
    if (count % 2 == 1)
        return v[count / 2];                        // lẻ: đúng 1 phần tử ở giữa
    return (v[count / 2 - 1] + v[count / 2]) / 2.0; // chẵn: trung bình 2 phần tử ở giữa
}
