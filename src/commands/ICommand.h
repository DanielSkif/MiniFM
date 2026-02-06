#pragma once
#include <string>
#include "Command.h"
#include "AppContext.h"

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual std::string name() const = 0;
    virtual std::string help() const = 0;
    virtual void execute(const Command& cmd, AppContext& ctx) = 0;
};