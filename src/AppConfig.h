#pragma once

#include <chrono>
#include <filesystem>

struct AppConfig {
    std::filesystem::path scanPath;
    std::filesystem::path outputPath;
    std::chrono::seconds interval{60};
    bool httpMode = false;

    static AppConfig fromCommandLine(int argc, char* argv[]);
};
