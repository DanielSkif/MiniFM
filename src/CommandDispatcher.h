#pragma once
#include "Command.h"
#include "AppContext.h"
#include <memory>
#include <unordered_map>
#include <string>
#include <vector>

class ICommand;

class CommandDispatcher {
public:
    void add(std::unique_ptr<ICommand> cmd);
    void execute(const Command& cmd, AppContext& ctx);

    std::vector<std::string> commandNames() const;
    std::string helpText() const;

private:
    std::unordered_map<std::string, std::unique_ptr<ICommand>> commands;
};