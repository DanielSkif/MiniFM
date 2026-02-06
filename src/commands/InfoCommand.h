#pragma once
#include "ICommand.h"

class InfoCommand : public ICommand {
public:
    std::string name() const override;
    std::string help() const override;
    void execute(const Command& cmd, AppContext& ctx) override;
};