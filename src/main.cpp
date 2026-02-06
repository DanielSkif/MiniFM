#include <iostream>
#include <string>

#include "AppContext.h"
#include "CommandParser.h"
#include "CommandDispatcher.h"
#include "FileSystemService.h"

#include "commands/HelpCommand.h"
#include "commands/ExitCommand.h"
#include "commands/PwdCommand.h"
#include "commands/LsCommand.h"
#include "commands/CdCommand.h"
#include "commands/InfoCommand.h"
#include "commands/MkdirCommand.h"
#include "commands/TouchCommand.h"
#include "commands/RmCommand.h"
#include "commands/RmdirCommand.h"
#include "commands/RenameCommand.h"
#include "commands/CpCommand.h"
#include "commands/MvCommand.h"

int main() {
    AppContext ctx;
    FileSystemService fs;
    CommandParser parser;
    CommandDispatcher dispatcher;

    // Register commands (polymorphism)
    dispatcher.add(std::make_unique<PwdCommand>());
    dispatcher.add(std::make_unique<LsCommand>(fs));
    dispatcher.add(std::make_unique<CdCommand>(fs));
    dispatcher.add(std::make_unique<InfoCommand>());
    dispatcher.add(std::make_unique<MkdirCommand>(fs));
    dispatcher.add(std::make_unique<TouchCommand>(fs));
    dispatcher.add(std::make_unique<RmCommand>(fs));
    dispatcher.add(std::make_unique<RmdirCommand>(fs));
    dispatcher.add(std::make_unique<RenameCommand>(fs));
    dispatcher.add(std::make_unique<CpCommand>(fs));
    dispatcher.add(std::make_unique<MvCommand>(fs));
    dispatcher.add(std::make_unique<ExitCommand>());

    // Help command needs dispatcher reference (to print all helps)
    dispatcher.add(std::make_unique<HelpCommand>(dispatcher));

    std::cout << "MiniFM (C++17) - type 'help' for commands.\n";

    while (ctx.running) {
        std::cout << "minifm:" << ctx.currentDir.string() << "$ " << std::flush;

        std::string line;
        if (!std::getline(std::cin, line)) break;

        auto cmd = parser.parse(line);
        dispatcher.execute(cmd, ctx);
    }

    std::cout << "Bye!\n";
    return 0;
}