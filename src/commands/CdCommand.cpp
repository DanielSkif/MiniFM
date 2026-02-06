#include "CdCommand.h"
#include "Utils.h"
#include <iostream>

CdCommand::CdCommand(const FileSystemService& f) : fs(f) {}

std::string CdCommand::name() const { return "cd"; }
std::string CdCommand::help() const { return "cd <path> - change current directory"; }

void CdCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 1) {
        std::cout << "Usage: cd <path>\n";
        return;
    }
    auto p = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    if (!fs.exists(p)) throw std::runtime_error("Path not found: " + p.string());
    if (!fs.isDirectory(p)) throw std::runtime_error("Not a directory: " + p.string());

    ctx.currentDir = std::filesystem::canonical(p);
}