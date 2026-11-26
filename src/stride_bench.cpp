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

// Như sumStride nhưng dùng 4 tổng độc lập để phá chuỗi phụ thuộc của phép cộng
double sumStride4(const std::vector<double> &a, std::size_t stride)
{
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    for (std::size_t start = 0; start < stride; ++start)
    {
        std::size_t i = start;
        for (; i + 3 * stride < a.size(); i += 4 * stride) // mỗi bước xử lý 4 phần tử của lượt
        {
            s0 += a[i];
            s1 += a[i + stride];
            s2 += a[i + 2 * stride];
            s3 += a[i + 3 * stride];
        }
        for (; i < a.size(); i += stride) // phần dư (< 4 phần tử)
            s0 += a[i];
    }
    return s0 + s1 + s2 + s3;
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

    std::cout << "stride,ns_1acc,ns_4acc\n";

    for (std::size_t stride : {1u, 2u, 4u, 8u, 16u, 32u, 64u, 128u})
    {
        std::vector<double> times;
        std::vector<double> times4;
        for (int r = 0; r < reps; ++r)
        {
            auto t0 = std::chrono::steady_clock::now();
            double s = sumStride(a, stride);
            auto t1 = std::chrono::steady_clock::now();

            auto t3 = std::chrono::steady_clock::now();
            double s4 = sumStride4(a, stride);
            auto t4 = std::chrono::steady_clock::now();

            // TODO 2: nếu s != n thì in lỗi ra std::cerr và return 1
            if (s != n)
            {
                std::cerr << "Sai tổng: stride=" << stride << " s=" << s << "\n";
                return 1;
            }
            // TODO 3: đổi (t1 - t0) sang nanosecond (kiểu double), chia cho n, rồi push_back vào times
            times.push_back(std::chrono::duration<double, std::nano>(t1 - t0).count() / n);

            if (s4 != n)
            {
                std::cerr << "Sai tổng: stride4=" << stride << " s4=" << s4 << "\n";
                return 1;
            }
            times4.push_back(std::chrono::duration<double, std::nano>(t4 - t3).count() / n);
        }
        // TODO 4: sort times, lấy phần tử ở giữa (median), in ra "stride,median"
        std::cout << stride << "," << medianOf(times) << "," << medianOf(times4) << "\n";
    }
}