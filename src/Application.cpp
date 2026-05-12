#include "src/Application.h"

#include <thread>
#include <utility>
#include <fstream>
#include <stdexcept>

#include "src/HttpServer.h"
#include "src/MediaFiles.h"
#include "src/MediaScanner.h"
#include "src/SharedMediaState.h"
#include "Application.h"


Application::Application(AppConfig config)
    : config(std::move(config)) {
}

void Application::run() {
    if (config.httpMode)
        runHttpMode();
    else
        runFileMode();
}

void Application::runFileMode() {
    MediaScanner scanner(config.scanPath);

    while (true) {
        writeOutputFile(scanner.scan().serialize());
        std::this_thread::sleep_for(config.interval); //todo: account for time spent on I/O
    }
}

void Application::runHttpMode() {
    MediaScanner scanner(config.scanPath);
    SharedMediaState state;
    state.set(scanner.scan().serialize());

    std::jthread updater([&scanner, &state, interval = config.interval](std::stop_token stopToken) {
        while (!stopToken.stop_requested()) {
            std::this_thread::sleep_for(interval); //todo: account for time spent on I/O

            if (!stopToken.stop_requested())
                state.set(scanner.scan().serialize());
        }
    });

    HttpServer server(state, 1234);
    server.run();
}

void Application::writeOutputFile(std::string content) {
    // we don't write to the output path right away because we don't want to corrupt it if something goes wrong midway
    auto temporaryPath = config.outputPath;
    temporaryPath += ".tmp"; 

    {
        std::ofstream output(temporaryPath, std::ios::binary | std::ios::trunc);
        if (!output)
            throw std::runtime_error("failed to open temporary output file: " + temporaryPath.string());
        output << content;
        if (!output)
            throw std::runtime_error("failed to write temporary output file: " + temporaryPath.string());
    }

    std::error_code error;
    std::filesystem::rename(temporaryPath, config.outputPath, error);
    if (error)
        throw std::runtime_error("failed to replace output file: " + error.message());
}
