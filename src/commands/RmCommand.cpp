#include "RmCommand.h"
#include "Utils.h"
#include <iostream>
#include <filesystem>

RmCommand::RmCommand(const FileSystemService& f) : fs(f) {}

std::string RmCommand::name() const { return "rm"; }
std::string RmCommand::help() const { return "rm <path> - remove file (asks confirmation)"; }

void RmCommand::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.args.size() != 1) {
        std::cout << "Usage: rm <path>\n";
        return;
    }
    auto p = utils::resolvePath(ctx.currentDir, cmd.args[0]);
    if (!std::filesystem::exists(p)) throw std::runtime_error("Not found: " + p.string());
    if (std::filesystem::is_directory(p)) throw std::runtime_error("Use rmdir for directories.");

    if (!utils::confirm("Remove file '" + p.string() + "'?")) return;
    fs.removeFile(p);
}