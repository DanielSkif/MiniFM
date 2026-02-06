#include "TouchCommand.h"
#include "Utils.h"
#include <iostream>

TouchCommand::TouchCommand(const FileSystemService& f) : fs(f) {}

std::string TouchCommand::name() const { return "touch"; }
std::string TouchCommand::help() const { return "touch <name> - create empty file"; }

void TouchCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 1) {
        std::cout << "Usage: touch <name>\n";
        return;
    }
    auto p = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    fs.touchFile(p);
}