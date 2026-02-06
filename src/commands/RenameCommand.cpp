#include "RenameCommand.h"
#include "Utils.h"
#include <iostream>
#include <filesystem>

RenameCommand::RenameCommand(const FileSystemService& f) : fs(f) {}

std::string RenameCommand::name() const { return "rename"; }
std::string RenameCommand::help() const { return "rename <old> <new> - rename/move path"; }

void RenameCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 2) {
        std::cout << "Usage: rename <old> <new>\n";
        return;
    }
    auto from = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    auto to   = utils::resolvePath(ctx.currentDir, cmd.args[1]);

    if (!std::filesystem::exists(from)) throw std::runtime_error("Not found: " + from.string());
    if (std::filesystem::exists(to)) throw std::runtime_error("Destination exists: " + to.string());

    fs.renamePath(from, to);
}