#include "src/AppConfig.h"

#include <charconv>
#include <cstdlib>
#include <stdexcept>


void AppConfig::setDefaultPaths() {
    const char* homePath = std::getenv("HOME");
    if (homePath == nullptr || std::string_view(homePath).empty())
        throw std::runtime_error("HOME environment variable is not set");

    scanPath = homePath;
    outputPath = scanPath / ".media_files";
}

void AppConfig::validateScanPath() const {
    std::error_code error;
    if (!std::filesystem::exists(scanPath, error) || error)
        throw std::invalid_argument("scan path does not exist: " + scanPath.string());
    if (!std::filesystem::is_directory(scanPath, error) || error)
        throw std::invalid_argument("scan path is not a directory: " + scanPath.string());
}

AppConfig AppConfig::fromCommandLine(int argc, char* argv[]) {
    AppConfig config;

    for (int index = 1; index < argc; ++index) {
        const std::string_view arg = argv[index];
        if (arg == "--http") {
            config.httpMode = true;
        } else if (arg == "--path") {
            config.scanPath = config.takeOptionValue(index, argc, argv, "--path");
        } else if (arg == "--interval") {
            config.interval = config.parseInterval(config.takeOptionValue(index, argc, argv, "--interval"));
        } else {
            throw std::invalid_argument("unknown argument: " + std::string(arg));
        }
    }

    if (config.scanPath.empty()) {
        config.setDefaultPaths();        
    }
    config.validateScanPath();
    return config;
}

std::string AppConfig::takeOptionValue(int& index, int argc, char* argv[], std::string_view optionName) {
    if (index + 1 >= argc)
        throw std::invalid_argument(std::string(optionName) + " requires a value");

    ++index;
    return argv[index];
}

std::chrono::seconds AppConfig::parseInterval(std::string_view value) {
    long long seconds = 0;
    const char* begin = value.data();
    const char* end = value.data() + value.size();
    const auto result = std::from_chars(begin, end, seconds);
    if (result.ec != std::errc{} || result.ptr != end || seconds <= 0)
        throw std::invalid_argument("--interval must be a positive integer number of seconds");
    return std::chrono::seconds(seconds);
}
