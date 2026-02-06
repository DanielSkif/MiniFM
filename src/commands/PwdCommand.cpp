#include "PwdCommand.h"
#include <iostream>

std::string PwdCommand::name() const { return "pwd"; }
std::string PwdCommand::help() const { return "pwd - print current directory"; }

void PwdCommand::execute(const Command&, AppContext& ctx) {
    std::cout << ctx.currentDir.string() << "\n";
}