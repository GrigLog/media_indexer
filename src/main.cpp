#include <exception>
#include <iostream>
#include <string_view>

#include "src/AppConfig.h"
#include "src/Application.h"


bool hasHelpArgument(int argc, char* argv[]) {
    for (int index = 1; index < argc; ++index) {
        const std::string_view arg = argv[index];
        if (arg == "--help" || arg == "-h")
            return true;
    }
    return false;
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

int main(int argc, char* argv[]) {
    if (hasHelpArgument(argc, argv)) {
        printUsage(std::cout, argc > 0 ? argv[0] : "media_indexer");
        return 0;
    }

    try {
        AppConfig config = AppConfig::fromCommandLine(argc, argv);
        Application application(config);
        application.run();

        return 0;
    } catch(const std::exception& error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    }
}
