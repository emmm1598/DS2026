#include <chrono>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "sort.hpp"

namespace {

struct Record {
    int id;
    int station;
    int error;
};

int absolute_error(const Record& record) {
    return record.error < 0 ? -record.error : record.error;
}

struct AbsCompare {
    bool operator()(const Record& a, const Record& b) const {
        return absolute_error(a) < absolute_error(b);
    }
};

bool read_records(const std::string& path, mystl::vector<Record>& records,
                  std::string& error) {
    std::ifstream input(path.c_str());
    if (!input) {
        error = "无法打开文件: " + path;
        return false;
    }
    long long n = 0;
    if (!(input >> n) || n < 0) {
        error = "记录数格式错误";
        return false;
    }
    records.reserve(static_cast<mystl::size_type>(n));
    for (long long i = 0; i < n; ++i) {
        Record record;
        if (!(input >> record.id >> record.station >> record.error)) {
            error = "记录不足或字段格式错误";
            return false;
        }
        records.push_back(record);
    }
    return true;
}

bool write_records(const std::string& path, const mystl::vector<Record>& records,
                   std::string& error) {
    std::ofstream output(path.c_str());
    if (!output) {
        error = "无法写入文件: " + path;
        return false;
    }
    output << records.size() << '\n';
    for (mystl::size_type i = 0; i < records.size(); ++i) {
        output << records[i].id << ' ' << records[i].station << ' '
               << records[i].error << '\n';
    }
    return true;
}

bool verify_sorted(const mystl::vector<Record>& records) {
    for (mystl::size_type i = 1; i < records.size(); ++i) {
        if (absolute_error(records[i]) < absolute_error(records[i - 1])) {
            return false;
        }
    }
    return true;
}

unsigned long long rank_for_percent(unsigned long long n, unsigned long long p) {
    return (n * p + 99) / 100;
}

void print_summary(const mystl::vector<Record>& sorted) {
    unsigned long long n = static_cast<unsigned long long>(sorted.size());
    unsigned long long out = 0;
    for (mystl::size_type i = 0; i < sorted.size(); ++i) {
        if (absolute_error(sorted[i]) > 100) ++out;
    }
    unsigned long long p50 = rank_for_percent(n, 50);
    unsigned long long p95 = rank_for_percent(n, 95);
    unsigned long long p99 = rank_for_percent(n, 99);
    std::cout << "记录数 " << n << '\n';
    std::cout << "P50=" << (p50 ? absolute_error(sorted[static_cast<mystl::size_type>(p50 - 1)]) : 0)
              << " P95=" << (p95 ? absolute_error(sorted[static_cast<mystl::size_type>(p95 - 1)]) : 0)
              << " P99=" << (p99 ? absolute_error(sorted[static_cast<mystl::size_type>(p99 - 1)]) : 0)
              << " 最大绝对误差=" << (n ? absolute_error(sorted[static_cast<mystl::size_type>(n - 1)]) : 0)
              << " 超差数=" << out << '\n';
}

void print_abs_sequence(const mystl::vector<Record>& records) {
    for (mystl::size_type i = 0; i < records.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << absolute_error(records[i]);
    }
    std::cout << '\n';
}

void sort_by_algorithm(mystl::vector<Record>& records, const std::string& algorithm,
                       mystl::sort_statistics& stats) {
    AbsCompare compare;
    if (algorithm == "shell") {
        mystl::shell_sort(records, compare, stats);
    } else if (algorithm == "quick") {
        mystl::quick_sort(records, compare, stats);
    } else if (algorithm == "merge") {
        mystl::merge_sort(records, compare, stats);
    } else if (algorithm == "heap") {
        mystl::heap_sort(records, compare, stats);
    } else if (algorithm == "insertion") {
        mystl::insertion_sort(records, compare, stats);
    } else {
        mystl::quick_sort(records, compare, stats);
    }
}

int run_demo() {
    mystl::vector<Record> records;
    std::string error;
    std::string path = "exp/exp4/data/readings_demo.txt";
    if (!read_records(path, records, error)) {
        path = "data/readings_demo.txt";
        if (!read_records(path, records, error)) {
            std::cerr << error << '\n';
            return 1;
        }
    }
    std::cout << "实验四 计量检测记录排序（演示，n=" << records.size() << "）\n";
    std::cout << "原始绝对误差: ";
    print_abs_sequence(records);
    mystl::sort_statistics stats;
    mystl::shell_sort_with_callback(
        records, AbsCompare(), stats,
        [](const mystl::vector<Record>& current, mystl::size_type gap) {
            std::cout << "增量 " << gap << " 后为: ";
            print_abs_sequence(current);
        });
    std::cout << "排序结果: ";
    print_abs_sequence(records);
    print_summary(records);
    return 0;
}

int run_sort_file(const std::string& input_path, const std::string& output_path,
                  const std::string& algorithm, bool write_output) {
    mystl::vector<Record> records;
    std::string error;
    if (!read_records(input_path, records, error)) {
        std::cerr << error << '\n';
        return 1;
    }
    mystl::sort_statistics stats;
    sort_by_algorithm(records, algorithm, stats);
    if (!verify_sorted(records)) {
        std::cerr << "排序校验失败\n";
        return 1;
    }
    if (write_output && !write_records(output_path, records, error)) {
        std::cerr << error << '\n';
        return 1;
    }
    print_summary(records);
    return 0;
}

struct BenchmarkRow {
    std::string pattern;
    unsigned long long n;
    std::string algorithm;
    unsigned long long comparisons;
    unsigned long long moves;
    double seconds;
};

void median_three(double& a, double& b, double& c) {
    if (b < a) {
        double t = a;
        a = b;
        b = t;
    }
    if (c < b) {
        double t = b;
        b = c;
        c = t;
    }
    if (b < a) {
        double t = a;
        a = b;
        b = t;
    }
    (void)a;
    (void)c;
}

bool benchmark_one(const std::string& path, const std::string& pattern,
                   const std::string& algorithm, BenchmarkRow& row,
                   bool verbose) {
    mystl::vector<Record> original;
    std::string error;
    if (!read_records(path, original, error)) {
        std::cerr << error << '\n';
        return false;
    }
    double times[3] = {0.0, 0.0, 0.0};
    mystl::sort_statistics stats[3];
    for (int trial = 0; trial < 3; ++trial) {
        mystl::vector<Record> work = original;
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        sort_by_algorithm(work, algorithm, stats[trial]);
        std::chrono::steady_clock::time_point finish = std::chrono::steady_clock::now();
        times[trial] = std::chrono::duration<double>(finish - start).count();
        if (!verify_sorted(work)) {
            std::cerr << "排序校验失败: " << path << " " << algorithm << '\n';
            return false;
        }
    }
    median_three(times[0], times[1], times[2]);
    row.pattern = pattern;
    row.n = static_cast<unsigned long long>(original.size());
    row.algorithm = algorithm;
    row.comparisons = stats[1].comparisons;
    row.moves = stats[1].moves;
    row.seconds = times[1];
    if (verbose) {
        std::cerr << "benchmark " << pattern << " n=" << row.n << " " << algorithm
                  << " time=" << row.seconds << '\n';
    }
    return true;
}

int run_benchmarks(const std::string& csv_path) {
    std::ofstream file;
    std::ostream* output = &std::cout;
    if (!csv_path.empty()) {
        file.open(csv_path.c_str());
        if (!file) {
            std::cerr << "无法写入 CSV: " << csv_path << '\n';
            return 1;
        }
        output = &file;
    }
    *output << "pattern,n,algorithm,comparisons,moves,seconds\n";
    const char* patterns[] = {"random", "nearly_sorted", "by_station"};
    const unsigned long long sizes[] = {10000ULL, 100000ULL, 1000000ULL};
    const char* algorithms[] = {"shell", "quick", "merge", "heap"};
    for (int p = 0; p < 3; ++p) {
        for (int s = 0; s < 3; ++s) {
            std::string path = "exp/exp4/data/benchmark/" + std::string(patterns[p]) +
                               "_" + std::to_string(sizes[s]) + ".txt";
            for (int a = 0; a < 4; ++a) {
                BenchmarkRow row;
                if (!benchmark_one(path, patterns[p], algorithms[a], row, true)) return 1;
                *output << row.pattern << ',' << row.n << ',' << row.algorithm << ','
                        << row.comparisons << ',' << row.moves << ','
                        << std::fixed << std::setprecision(6) << row.seconds << '\n';
            }
        }
    }
    for (int p = 0; p < 3; ++p) {
        std::string path = "exp/exp4/data/benchmark/" + std::string(patterns[p]) +
                           "_10000.txt";
        BenchmarkRow row;
        if (!benchmark_one(path, patterns[p], "insertion", row, true)) return 1;
        *output << row.pattern << ',' << row.n << ',' << row.algorithm << ','
                << row.comparisons << ',' << row.moves << ','
                << std::fixed << std::setprecision(6) << row.seconds << '\n';
    }
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 1 || std::string(argv[1]) == "demo") {
        return run_demo();
    }
    std::string command = argv[1];
    if (command == "sort" || command == "stats") {
        if (argc < 3) {
            std::cerr << "用法: exp4 " << command << " <input> [output] [algorithm]\n";
            return 1;
        }
        std::string input = argv[2];
        std::string output = argc >= 4 ? argv[3] : "sorted.txt";
        std::string algorithm = argc >= 5 ? argv[4] : "quick";
        bool write_output = command == "sort";
        return run_sort_file(input, output, algorithm, write_output);
    }
    if (command == "benchmark") {
        std::string csv = argc >= 3 ? argv[2] : "";
        return run_benchmarks(csv);
    }
    std::cerr << "用法: exp4 [demo|sort <input> [output] [algorithm]|stats <input> [algorithm]|benchmark [csv]]\n";
    return 1;
}
