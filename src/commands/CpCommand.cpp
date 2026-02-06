#include "CpCommand.h"
#include "Utils.h"
#include <iostream>
#include <filesystem>

CpCommand::CpCommand(const FileSystemService& f) : fs(f) {}

std::string CpCommand::name() const { return "cp"; }
std::string CpCommand::help() const { return "cp <src> <dst> - copy file"; }

void CpCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 2) {
        std::cout << "Usage: cp <src> <dst>\n";
        return;
    }
    auto src = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    auto dst = utils::resolvePath(ctx.currentDir, cmd.args[1]);

    if (!std::filesystem::exists(src)) throw std::runtime_error("Source not found: " + src.string());
    if (!std::filesystem::is_regular_file(src)) throw std::runtime_error("Source is not a file.");

    bool overwrite = false;
    if (std::filesystem::exists(dst)) {
        overwrite = utils::confirm("Destination exists. Overwrite '" + dst.string() + "'?");
        if (!overwrite) return;
    }

    fs.copyFile(src, dst, overwrite);
}