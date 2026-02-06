#include "FileSystemService.h"
#include <fstream>
#include <system_error>

std::vector<std::filesystem::directory_entry>
FileSystemService::list(const std::filesystem::path& dir) const {
    std::vector<std::filesystem::directory_entry> out;
    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        out.push_back(entry);
    }
    return out;
}

bool FileSystemService::isDirectory(const std::filesystem::path& p) const {
    return std::filesystem::is_directory(p);
}

bool FileSystemService::exists(const std::filesystem::path& p) const {
    return std::filesystem::exists(p);
}

void FileSystemService::makeDir(const std::filesystem::path& p) const {
    std::filesystem::create_directories(p);
}

void FileSystemService::touchFile(const std::filesystem::path& p) const {
    // Create if doesn't exist, update timestamp by opening append.
    std::ofstream ofs(p.string(), std::ios::app);
    if (!ofs) {
        throw std::runtime_error("Cannot create/open file: " + p.string());
    }
}

void FileSystemService::removeFile(const std::filesystem::path& p) const {
    if (!std::filesystem::remove(p)) {
        throw std::runtime_error("Failed to remove: " + p.string());
    }
}

void FileSystemService::removeEmptyDir(const std::filesystem::path& p) const {
    // remove() works for empty dir; throws if not empty on some systems.
    if (!std::filesystem::remove(p)) {
        throw std::runtime_error("Failed to remove directory: " + p.string());
    }
}

void FileSystemService::renamePath(const std::filesystem::path& from, const std::filesystem::path& to) const {
    std::filesystem::rename(from, to);
}

void FileSystemService::copyFile(const std::filesystem::path& from,
                                 const std::filesystem::path& to,
                                 bool overwrite) const {
    auto opt = overwrite ? std::filesystem::copy_options::overwrite_existing
                         : std::filesystem::copy_options::none;
    if (!std::filesystem::copy_file(from, to, opt)) {
        throw std::runtime_error("Copy failed: " + from.string() + " -> " + to.string());
    }
}

void FileSystemService::moveFile(const std::filesystem::path& from,
                                 const std::filesystem::path& to,
                                 bool overwrite) const {
    // Try rename first (fast). If it fails (e.g., cross-device), fallback to copy+remove.
    try {
        if (overwrite && std::filesystem::exists(to)) {
            std::filesystem::remove(to);
        }
        std::filesystem::rename(from, to);
    } catch (const std::filesystem::filesystem_error&) {
        // Fallback
        copyFile(from, to, overwrite);
        removeFile(from);
    }
}