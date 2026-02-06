#include "ExitCommand.h"

std::string ExitCommand::name() const { return "exit"; }
std::string ExitCommand::help() const { return "exit - quit the program"; }

void ExitCommand::execute(const Command&, AppContext& ctx) {
    ctx.running = false;
}