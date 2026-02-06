#include "MvCommand.h"
#include "Utils.h"
#include <iostream>
#include <filesystem>

MvCommand::MvCommand(const FileSystemService& f) : fs(f) {}

std::string MvCommand::name() const { return "mv"; }
std::string MvCommand::help() const { return "mv <src> <dst> - move/rename file"; }

void MvCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 2) {
        std::cout << "Usage: mv <src> <dst>\n";
        return;
    }
    auto src = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    auto dst = utils::resolvePath(ctx.currentDir, cmd.args[1]);

    if (!std::filesystem::exists(src)) throw std::runtime_error("Source not found: " + src.string());
    if (!std::filesystem::is_regular_file(src)) throw std::runtime_error("This mv supports files only.");

    bool overwrite = false;
    if (std::filesystem::exists(dst)) {
        overwrite = utils::confirm("Destination exists. Overwrite '" + dst.string() + "'?");
        if (!overwrite) return;
    }

    fs.moveFile(src, dst, overwrite);
}