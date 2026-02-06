#include "InfoCommand.h"
#include "Utils.h"
#include <iostream>
#include <filesystem>

std::string InfoCommand::name() const { return "info"; }
std::string InfoCommand::help() const { return "info <path> - show file/directory details"; }

void InfoCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 1) {
        std::cout << "Usage: info <path>\n";
        return;
    }
    auto p = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    if (!std::filesystem::exists(p)) throw std::runtime_error("Not found: " + p.string());

    std::error_code ec;
    auto st = std::filesystem::status(p, ec);
    if (ec) throw std::runtime_error("Cannot stat: " + p.string());

    std::cout << "Path: " << p.string() << "\n";
    std::cout << "Type: ";
    if (std::filesystem::is_directory(st)) std::cout << "Directory\n";
    else if (std::filesystem::is_regular_file(st)) std::cout << "Regular file\n";
    else if (std::filesystem::is_symlink(st)) std::cout << "Symlink\n";
    else std::cout << "Other\n";

    if (std::filesystem::is_regular_file(st)) {
        auto sz = std::filesystem::file_size(p, ec);
        if (!ec) std::cout << "Size: " << utils::humanSize(sz) << " (" << sz << " bytes)\n";
    }

    auto pr = st.permissions();
    std::cout << "Perms: " << utils::permsToString(pr) << "\n";

    auto ft = std::filesystem::last_write_time(p, ec);
    if (!ec) std::cout << "Modified: " << utils::formatFileTime(ft) << "\n";
}