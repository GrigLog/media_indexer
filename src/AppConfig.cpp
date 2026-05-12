#include "src/AppConfig.h"

#include <charconv>
#include <cstdlib>
#include <stdexcept>
#include <string>


static std::string takeOptionValue(int& index, int argc, char* argv[], std::string_view optionName) {
    if(index + 1 >= argc)
        throw std::invalid_argument(std::string(optionName) + " requires a value");

    ++index;
    return argv[index];
}

static std::chrono::seconds parseInterval(std::string_view value) {
    long long seconds = 0;
    const auto* begin = value.data();
    const auto* end = value.data() + value.size();
    const auto result = std::from_chars(begin, end, seconds);

    if(result.ec != std::errc{} || result.ptr != end || seconds <= 0)
        throw std::invalid_argument("--interval must be a positive integer number of seconds");

    return std::chrono::seconds(seconds);
}

static void validateScanPath(const std::filesystem::path& path) {
    std::error_code error;

    if(!std::filesystem::exists(path, error) || error)
        throw std::invalid_argument("scan path does not exist: " + path.string());

    if(!std::filesystem::is_directory(path, error) || error)
        throw std::invalid_argument("scan path is not a directory: " + path.string());
}

AppConfig parseCommandLine(int argc, char* argv[]) {
    const auto homePath = getHomeDirectory();

    AppConfig config;
    config.scanPath = homePath;
    config.outputPath = homePath / ".media_files";

    for(int index = 1; index < argc; ++index) {
        const std::string_view arg = argv[index];

        if(arg == "--help" || arg == "-h") {
            config.showHelp = true;
        } else if(arg == "--http") {
            config.httpMode = true;
        } else if(arg == "--path") {
            config.scanPath = takeOptionValue(index, argc, argv, "--path");
        } else if(arg == "--interval") {
            config.interval = parseInterval(takeOptionValue(index, argc, argv, "--interval"));
        } else {
            throw std::invalid_argument("unknown argument: " + std::string(arg));
        }
    }

    if(!config.showHelp)
        validateScanPath(config.scanPath);

    return config;
}

std::filesystem::path getHomeDirectory() {
    const auto* home = std::getenv("HOME");

    if(home == nullptr || std::string_view(home).empty())
        throw std::runtime_error("HOME environment variable is not set");

    return home;
}

void printUsage(std::ostream& out, std::string_view programName) {
    out << "Usage: " << programName << " [--path <directory>] [--interval <seconds>] [--http]\n"
        << "\n"
        << "Options:\n"
        << "  --path <directory>    Directory to scan recursively. Default: $HOME\n"
        << "  --interval <seconds>  Scan interval in seconds. Default: 60\n"
        << "  --http                Serve JSON at http://localhost:1234/media_files instead of writing a file\n"
        << "  -h, --help            Show this help message\n";
}
