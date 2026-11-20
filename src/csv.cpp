#include "csv.hpp"
#include "build_info.hpp"
#include <ctime>
#include <sstream>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <string>

namespace
{ // hàm phụ chỉ dùng trong file này

    // Bọc giá trị trong "..." và nhân đôi mọi dấu " bên trong (RFC 4180)
    std::string csvQuote(const std::string &s)
    {
        std::string out = "\"";
        for (char c : s)
        {
            if (c == '"')
            {
                out += "\"\"";
            }
            else
            {
                out += c;
            }
        }
        out += "\"";
        return out;
    }

    // Thời điểm chạy, dạng 2026-11-19T20:15:03 (giờ máy)
    std::string nowTimestamp()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm = *std::localtime(&t);
        std::ostringstream os;
        os << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
        return os.str();
    }

}

void saveCsv(int n, double ijkMedian, double ikjMedian, int trials)
{
    std::filesystem::create_directories("results");

    std::string path = "results/matmul_results_v2.csv";

    bool needHeader = !std::filesystem::exists(path) || std::filesystem::file_size(path) == 0;

    std::ofstream file(path, std::ios::app);

    if (!file)
    {
        std::cerr << "Cannot open CSV file\n";
        return;
    }

    if (needHeader)
    {
        file << "n,ijk_ms,ikj_ms,speedup,trials,build_type,cxx_flags,sanitizer,compiler,timestamp\n";
    }

    double speedup = ijkMedian / ikjMedian;

    file << std::fixed << std::setprecision(6);

    file << n << "," << ijkMedian << "," << ikjMedian << "," << speedup;

    file << "," << trials;

    file << "," << csvQuote(BENCH_BUILD_TYPE);

    file << "," << csvQuote(BENCH_CXX_FLAGS);

    file << "," << csvQuote(BENCH_SANITIZER);

    file << "," << csvQuote(BENCH_COMPILER);

    file << "," << csvQuote(nowTimestamp()) << "\n";
}
