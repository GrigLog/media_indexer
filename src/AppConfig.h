#pragma once

#include <chrono>
#include <filesystem>
#include <string>
#include <string_view>

struct AppConfig {
    std::filesystem::path scanPath;
    std::filesystem::path outputPath;
    std::chrono::seconds interval{60};
    bool httpMode = false;

    static AppConfig fromCommandLine(int argc, char* argv[]);

protected:
    void setDefaultPaths();
    void validateScanPath() const;

    static std::string takeOptionValue(int& index, int argc, char* argv[], std::string_view optionName);
    static std::chrono::seconds parseInterval(std::string_view value);
};
