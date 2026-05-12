#pragma once

#include <chrono>
#include <filesystem>
#include <iosfwd>
#include <string_view>

struct AppConfig {
    std::filesystem::path scanPath;
    std::filesystem::path outputPath;
    std::chrono::seconds interval{60};
    bool httpMode = false;
    bool showHelp = false;

    static AppConfig fromCommandLine(int argc, char* argv[]);
};
