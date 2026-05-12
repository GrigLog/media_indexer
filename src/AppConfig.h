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
};

AppConfig parseCommandLine(int argc, char* argv[]);
std::filesystem::path getHomeDirectory();
void printUsage(std::ostream& out, std::string_view programName);
