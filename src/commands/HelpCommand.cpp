#include "HelpCommand.h"
#include "CommandDispatcher.h"
#include <iostream>

HelpCommand::HelpCommand(const CommandDispatcher& d) : dispatcher(d) {}

std::string HelpCommand::name() const { return "help"; }
std::string HelpCommand::help() const { return "help - show this help"; }

void HelpCommand::execute(const Command&, AppContext&) {
    std::cout << dispatcher.helpText();
}