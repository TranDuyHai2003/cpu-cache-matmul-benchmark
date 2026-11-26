// Ngày 057: đo ảnh hưởng của cache line bằng cách đọc mảng với các stride khác nhau
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <vector>

// Đọc MỌI phần tử của a đúng 1 lần; chỉ khác thứ tự: nhảy cách nhau `stride` phần tử.
double sumStride(const std::vector<double> &a, std::size_t stride)
{
    double s = 0.0;
    for (std::size_t start = 0; start < stride; ++start)       // stride lượt
        for (std::size_t i = start; i < a.size(); i += stride) // mỗi lượt nhảy cóc
            s += a[i];
    return s;
}

// Median của các giá trị (nhận bản sao vì phải sort)
double medianOf(std::vector<double> v)
{
    std::sort(v.begin(), v.end());
    std::size_t count = v.size();
    if (count % 2 == 1)
        return v[count / 2];                        // lẻ: đúng 1 phần tử ở giữa
    return (v[count / 2 - 1] + v[count / 2]) / 2.0; // chẵn: trung bình 2 phần tử ở giữa
}

int main()
{
    if (medianOf({10, 11, 12, 13, 50}) != 12.0 || medianOf({10, 11, 12, 13}) != 11.5)
    {
        std::cerr << "medianOf sai\n";
        return 1;
    }

    constexpr std::size_t n = 8'000'000; // 64 MB, lớn hơn L3 (12 MB)
    constexpr int reps = 5;
    std::vector<double> a(n, 1.0); // tổng đúng luôn bằng n

    std::cout << "stride,ns_per_elem\n";
    for (std::size_t stride : {1u, 2u, 4u, 8u, 16u, 32u, 64u, 128u})
    {
        std::vector<double> times;
        for (int r = 0; r < reps; ++r)
        {
            auto t0 = std::chrono::steady_clock::now();
            double s = sumStride(a, stride);
            auto t1 = std::chrono::steady_clock::now();

            // TODO 2: nếu s != n thì in lỗi ra std::cerr và return 1
            if (s != n)
            {
                std::cerr << "Sai tổng: stride=" << stride << " s=" << s << "\n";
                return 1;
            }
            // TODO 3: đổi (t1 - t0) sang nanosecond (kiểu double), chia cho n, rồi push_back vào times
            times.push_back(std::chrono::duration<double, std::nano>(t1 - t0).count() / n);
        }
        // TODO 4: sort times, lấy phần tử ở giữa (median), in ra "stride,median"
        std::sort(times.begin(), times.end());
        std::cout << stride << "," << medianOf(times) << "\n";
    }
}