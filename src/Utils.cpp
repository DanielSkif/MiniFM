#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>

namespace utils {

std::string humanSize(std::uintmax_t bytes) {
    const char* suffix[] = {"B","KB","MB","GB","TB"};
    double count = static_cast<double>(bytes);
    int i = 0;
    while (count >= 1024.0 && i < 4) {
        count /= 1024.0;
        ++i;
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision((i == 0) ? 0 : 2) << count << " " << suffix[i];
    return oss.str();
}

std::string permsToString(std::filesystem::perms p) {
    auto bit = [&](std::filesystem::perms b, char c) {
        return (p & b) != std::filesystem::perms::none ? c : '-';
    };
    std::string s;
    s += bit(std::filesystem::perms::owner_read,  'r');
    s += bit(std::filesystem::perms::owner_write, 'w');
    s += bit(std::filesystem::perms::owner_exec,  'x');
    s += bit(std::filesystem::perms::group_read,  'r');
    s += bit(std::filesystem::perms::group_write, 'w');
    s += bit(std::filesystem::perms::group_exec,  'x');
    s += bit(std::filesystem::perms::others_read,  'r');
    s += bit(std::filesystem::perms::others_write, 'w');
    s += bit(std::filesystem::perms::others_exec,  'x');
    return s;
}

std::string formatFileTime(std::filesystem::file_time_type ft) {
    // C++17 workaround: convert file_time_type to system_clock time_point
    using namespace std::chrono;
    auto sctp = time_point_cast<system_clock::duration>(
        ft - std::filesystem::file_time_type::clock::now()
        + system_clock::now()
    );
    std::time_t t = system_clock::to_time_t(sctp);

    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

bool confirm(const std::string& question) {
    while (true) {
        std::cout << question << " (y/n): " << std::flush;
        std::string ans;
        if (!std::getline(std::cin, ans)) return false;
        if (ans == "y" || ans == "Y") return true;
        if (ans == "n" || ans == "N") return false;
        std::cout << "Please type 'y' or 'n'.\n";
    }
}

std::filesystem::path resolvePath(const std::filesystem::path& currentDir,
                                 const std::string& userPath) {
    std::filesystem::path p(userPath);
    if (p.is_relative()) return currentDir / p;
    return p;
}

} // namespace utils