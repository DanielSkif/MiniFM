#include "RmdirCommand.h"
#include "Utils.h"
#include <iostream>
#include <filesystem>

RmdirCommand::RmdirCommand(const FileSystemService& f) : fs(f) {}

std::string RmdirCommand::name() const { return "rmdir"; }
std::string RmdirCommand::help() const { return "rmdir <path> - remove empty directory"; }

void RmdirCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 1) {
        std::cout << "Usage: rmdir <path>\n";
        return;
    }
    auto p = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    if (!std::filesystem::exists(p)) throw std::runtime_error("Not found: " + p.string());
    if (!std::filesystem::is_directory(p)) throw std::runtime_error("Not a directory: " + p.string());

    if (!utils::confirm("Remove directory '" + p.string() + "'? (must be empty)")) return;
    fs.removeEmptyDir(p);
}