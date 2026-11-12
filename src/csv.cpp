#include "csv.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <string>

void saveCsv(int n, double ijkMedian, double ikjMedian)
{
    std::filesystem::create_directories("results");

    std::string path = "results/matmul_results.csv";

    bool needHeader = !std::filesystem::exists(path) || std::filesystem::file_size(path) == 0;

    std::ofstream file(path, std::ios::app);

    if (!file)
    {
        std::cerr << "Cannot open CSV file\n";
        return;
    }

    if (needHeader)
    {
        file << "n,ijk_ms,ikj_ms,speedup\n";
    }

    double speedup = ijkMedian / ikjMedian;

    file << std::fixed << std::setprecision(6);

    file << n << "," << ijkMedian << "," << ikjMedian << "," << speedup << "\n";
}
