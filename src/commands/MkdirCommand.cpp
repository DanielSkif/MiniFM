#include "MkdirCommand.h"
#include "Utils.h"
#include <iostream>

MkdirCommand::MkdirCommand(const FileSystemService& f) : fs(f) {}

std::string MkdirCommand::name() const { return "mkdir"; }
std::string MkdirCommand::help() const { return "mkdir <name> - create directory"; }

void MkdirCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 1) {
        std::cout << "Usage: mkdir <name>\n";
        return;
    }
    auto p = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    fs.makeDir(p);
}