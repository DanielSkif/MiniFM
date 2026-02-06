#pragma once
#include "ICommand.h"

class CommandDispatcher;

class HelpCommand : public ICommand {
public:
    explicit HelpCommand(const CommandDispatcher& dispatcher);
    std::string name() const override;
    std::string help() const override;
    void execute(const Command& cmd, AppContext& ctx) override;
private:
    const CommandDispatcher& dispatcher;
};
