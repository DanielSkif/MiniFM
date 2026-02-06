#include "CommandDispatcher.h"
#include "commands/ICommand.h"
#include <algorithm>
#include <iostream>
#include <sstream>

void CommandDispatcher::add(std::unique_ptr<ICommand> cmd) {
    commands[cmd->name()] = std::move(cmd);
}

void CommandDispatcher::execute(const Command& cmd, AppContext& ctx) {
    if (cmd.name.empty()) return;

    auto it = commands.find(cmd.name);
    if (it == commands.end()) {
        std::cout << "Unknown command: " << cmd.name << "\n";
        std::cout << "Type 'help' to see available commands.\n";
        return;
    }

    try {
        it->second->execute(cmd, ctx);
    } catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << "\n";
    }
}

std::vector<std::string> CommandDispatcher::commandNames() const {
    std::vector<std::string> names;
    names.reserve(commands.size());
    for (auto& kv : commands) names.push_back(kv.first);
    std::sort(names.begin(), names.end());
    return names;
}

std::string CommandDispatcher::helpText() const {
    auto names = commandNames();
    std::ostringstream oss;
    oss << "Available commands:\n";
    for (const auto& n : names) {
        auto it = commands.find(n);
        if (it != commands.end()) {
            oss << "  " << it->second->help() << "\n";
        }
    }
    return oss.str();
}