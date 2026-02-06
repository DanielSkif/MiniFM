#pragma once
#include "Command.h"
#include <string>

class CommandParser {
public:
    Command parse(const std::string& line) const;

private:
    static std::vector<std::string> tokenize(const std::string& line);
};