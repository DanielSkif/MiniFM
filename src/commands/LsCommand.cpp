#include "LsCommand.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

LsCommand::LsCommand(const FileSystemService& f) : fs(f) {}

std::string LsCommand::name() const { return "ls"; }
std::string LsCommand::help() const { return "ls [path] - list directory contents"; }

void LsCommand::execute(const Command& cmd, AppContext& ctx) {
    auto target = ctx.currentDir;
    if (!cmd.args.empty()) {
        target = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    }

    if (!fs.exists(target)) throw std::runtime_error("Path not found: " + target.string());
    if (!fs.isDirectory(target)) throw std::runtime_error("Not a directory: " + target.string());

    auto entries = fs.list(target);
    std::sort(entries.begin(), entries.end(), [](auto& a, auto& b){
        return a.path().filename().string() < b.path().filename().string();
    });

    std::cout << "Listing: " << target.string() << "\n";
    std::cout << std::left << std::setw(28) << "Name"
              << std::setw(8) << "Type"
              << std::setw(12) << "Size"
              << "Modified\n";
    std::cout << std::string(70, '-') << "\n";

    for (const auto& e : entries) {
        auto p = e.path();
        auto name = p.filename().string();

        std::string type = e.is_directory() ? "DIR" : "FILE";
        std::uintmax_t size = 0;
        if (e.is_regular_file()) {
            std::error_code ec;
            size = e.file_size(ec);
            if (ec) size = 0;
        }

        std::string mtime = "-";
        std::error_code ec;
        auto ft = e.last_write_time(ec);
        if (!ec) mtime = utils::formatFileTime(ft);

        std::cout << std::left << std::setw(28) << name
                  << std::setw(8) << type
                  << std::setw(12) << (e.is_regular_file() ? utils::humanSize(size) : "-")
                  << mtime << "\n";
    }
}
