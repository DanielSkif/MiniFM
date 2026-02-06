#pragma once
#include <filesystem>

struct AppContext {
    std::filesystem::path currentDir = std::filesystem::current_path();
    bool running = true;
};