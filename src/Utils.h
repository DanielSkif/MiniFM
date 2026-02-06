#pragma once
#include <string>
#include <filesystem>
#include <chrono>

namespace utils {
    std::string humanSize(std::uintmax_t bytes);
    std::string permsToString(std::filesystem::perms p);

    // Convert filesystem time to readable string (C++17 friendly)
    std::string formatFileTime(std::filesystem::file_time_type ft);

    // Prompt y/n confirmation
    bool confirm(const std::string& question);

    // Resolve a user path against current directory (handles relative paths)
    std::filesystem::path resolvePath(const std::filesystem::path& currentDir,
                                     const std::string& userPath);
}