#pragma once
#include <filesystem>
#include <vector>
#include <string>

class FileSystemService {
public:
    std::vector<std::filesystem::directory_entry> list(const std::filesystem::path& dir) const;

    bool isDirectory(const std::filesystem::path& p) const;
    bool exists(const std::filesystem::path& p) const;

    void makeDir(const std::filesystem::path& p) const;
    void touchFile(const std::filesystem::path& p) const;

    void removeFile(const std::filesystem::path& p) const;
    void removeEmptyDir(const std::filesystem::path& p) const;

    void renamePath(const std::filesystem::path& from, const std::filesystem::path& to) const;
    void copyFile(const std::filesystem::path& from, const std::filesystem::path& to, bool overwrite) const;
    void moveFile(const std::filesystem::path& from, const std::filesystem::path& to, bool overwrite) const;
};