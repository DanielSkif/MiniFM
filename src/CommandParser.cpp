#include "CommandParser.h"
#include <cctype>

std::vector<std::string> CommandParser::tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string cur;
    bool inQuotes = false;
    char quoteChar = '"';

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];

        if (!inQuotes && (c == '"' || c == '\'')) {
            inQuotes = true;
            quoteChar = c;
            continue;
        }
        if (inQuotes && c == quoteChar) {
            inQuotes = false;
            continue;
        }

        if (!inQuotes && std::isspace(static_cast<unsigned char>(c))) {
            if (!cur.empty()) {
                tokens.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) tokens.push_back(cur);
    return tokens;
}

Command CommandParser::parse(const std::string& line) const {
    auto tokens = tokenize(line);
    Command cmd;
    if (tokens.empty()) return cmd;

    cmd.name = tokens[0];
    for (size_t i = 1; i < tokens.size(); ++i)
        cmd.args.push_back(tokens[i]);

    return cmd;
}