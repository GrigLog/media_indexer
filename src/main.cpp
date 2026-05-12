#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <thread>

#include "src/AppConfig.h"
#include "src/HttpServer.h"
#include "src/MediaFiles.h"
#include "src/MediaScanner.h"
#include "src/OutputWriter.h"
#include "src/SharedMediaState.h"


static std::string scanToJson(const MediaScanner& scanner) {
    return serializeMediaFiles(scanner.scan());
}

static void runFileMode(const AppConfig& config) {
    const MediaScanner scanner(config.scanPath);

    for(;;) {
        writeAtomically(config.outputPath, scanToJson(scanner));
        std::this_thread::sleep_for(config.interval);
    }
}

static void runHttpMode(const AppConfig& config) {
    const MediaScanner scanner(config.scanPath);
    SharedMediaState state;
    state.set(scanToJson(scanner));

    std::jthread updater([&scanner, &state, interval = config.interval](std::stop_token stopToken) {
        while(!stopToken.stop_requested()) {
            std::this_thread::sleep_for(interval);

            if(!stopToken.stop_requested())
                state.set(scanToJson(scanner));
        }
    });

    const HttpServer server(state, 1234);
    server.run();
}

static bool hasHelpArgument(int argc, char* argv[]) {
    for(int index = 1; index < argc; ++index) {
        const std::string_view arg = argv[index];

        if(arg == "--help" || arg == "-h")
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
    if(hasHelpArgument(argc, argv)) {
        printUsage(std::cout, argc > 0 ? argv[0] : "media_indexer");
        return 0;
    }

    try {
        const auto config = AppConfig::fromCommandLine(argc, argv);

        if(config.httpMode)
            runHttpMode(config);
        else
            runFileMode(config);

        return 0;
    } catch(const std::exception& error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    }
}
