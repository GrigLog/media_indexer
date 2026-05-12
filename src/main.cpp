#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <thread>

#include "src/AppConfig.h"
#include "src/HttpServer.h"
#include "src/MediaFiles.h"
#include "src/MediaScanner.h"
#include "src/OutputWriter.h"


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

int main(int argc, char* argv[]) {
    try {
        const auto config = parseCommandLine(argc, argv);

        if(config.showHelp) {
            printUsage(std::cout, argc > 0 ? argv[0] : "media_indexer");
            return 0;
        }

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
