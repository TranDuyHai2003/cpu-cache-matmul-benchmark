// Ngày 057 phần 2: đo độ trễ từng tầng cache bằng pointer chasing
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
#include <cstdlib>    // std::aligned_alloc, std::free
#include <sys/mman.h> // madvise

constexpr std::size_t hops = 20'000'000;
constexpr int reps = 5;

// Hoán vị vòng ngẫu nhiên (Sattolo): đi theo next từ 0 sẽ qua đủ n ô rồi mới quay về 0
std::vector<std::size_t> makeCycle(std::size_t n, std::mt19937_64 &rng)
{
    // Sattolo: tạo hoán vị vòng ngẫu nhiên (một chu trình duy nhất qua cả n ô)
    std::vector<std::size_t> next(n);
    std::iota(next.begin(), next.end(), 0); // 0, 1, 2, ..., n-1
    for (std::size_t k = n - 1; k > 0; --k)
    {
        std::uniform_int_distribution<std::size_t> pick(0, k - 1); // chú ý: k-1, KHÔNG phải k
        std::swap(next[k], next[pick(rng)]);
    }
    return next;
}

// Đi từ ô 0, đếm số bước đến khi quay lại 0. Vòng đúng thì kết quả phải bằng n
std::size_t cycleLength(const std::vector<std::size_t> &next)
{
    std::size_t i = next[0];
    std::size_t len = 1;
    while (i != 0)
    {
        i = next[i];
        ++len;
    }
    return len;
}

// Đi `hops` bước theo next; trả về ô cuối cùng để compiler không xóa vòng lặp
std::size_t chase(const std::size_t *next, std::size_t hops)
{
    std::size_t i = 0;
    for (std::size_t h = 0; h < hops; ++h)
        i = next[i];
    return i;
}

double medianOf(std::vector<double> v)
{
    std::sort(v.begin(), v.end());
    std::size_t count = v.size();
    if (count % 2 == 1)
        return v[count / 2];                        // lẻ: đúng 1 phần tử ở giữa
    return (v[count / 2 - 1] + v[count / 2]) / 2.0; // chẵn: trung bình 2 phần tử ở giữa
}

// Cấp vùng nhớ cho n số size_t, căn theo 2 MB.
// huge = true: xin trang 2 MB; huge = false: cấm trang 2 MB (luôn dùng trang 4 KB)
std::size_t *allocPages(std::size_t n, bool huge)
{
    constexpr std::size_t kHuge = 2 * 1024 * 1024;
    // aligned_alloc yêu cầu kích thước là bội số của độ căn → làm tròn LÊN bội số 2 MB
    std::size_t bytes = (n * sizeof(std::size_t) + kHuge - 1) / kHuge * kHuge;
    void *p = std::aligned_alloc(kHuge, bytes);
    if (p != nullptr)
        madvise(p, bytes, huge ? MADV_HUGEPAGE : MADV_NOHUGEPAGE); // phải gọi TRƯỚC lần chạm đầu tiên
    return static_cast<std::size_t *>(p);
}

double measure(const std::size_t *next, std::size_t n, std::size_t &sink)
{
    std::vector<double> times;
    // warm-up 1 vòng (sink += chase(next, n)), rồi đo `reps` lần chase(next, hops),
    sink += chase(next, n);
    for (int r = 0; r < reps; ++r)
    {

        auto t0 = std::chrono::steady_clock::now();
        sink += chase(next, hops);
        auto t1 = std::chrono::steady_clock::now();

        times.push_back(std::chrono::duration<double, std::nano>(t1 - t0).count() / hops);
    }
    return medianOf(times);
}

// Trong main, với mỗi kb (sau khi đã kiểm tra cycleLength):

int main()
{

    std::mt19937_64 rng(42);
    std::size_t sink = 0;

    std::cout << "size_kb,ns_4k,ns_2m\n";
    for (std::size_t kb : {16u, 32u, 64u, 128u, 256u, 512u, 1024u, 2048u,
                           4096u, 8192u, 16384u, 32768u, 65536u})
    {
        std::size_t n = kb * 1024 / sizeof(std::size_t); // số ô vừa đúng kb kilobyte
        std::vector<std::size_t> next = makeCycle(n, rng);

        if (cycleLength(next) != n)
        {
            std::cerr << "Sai length: kb=" << kb << ",length=" << cycleLength(next) << "\n";
            return 1;
        }
        std::size_t *p4k = allocPages(n, false);
        std::size_t *p2m = allocPages(n, true);

        if (p4k == nullptr || p2m == nullptr)
        {
            std::cerr << "Cấp phát thất bại: kb=" << kb << "\n";
            return 1;
        }
        std::copy(next.begin(), next.end(), p4k);
        std::copy(next.begin(), next.end(), p2m);

        double testp4k = measure(p4k, n, sink);
        double testp2m = measure(p2m, n, sink);

        std::free(p4k);
        std::free(p2m);

        std::cout << kb << "," << testp4k << "," << testp2m << "\n";
    }
    std::cerr << "sink=" << sink << "\n"; // dùng sink để compiler không xóa chase
}
