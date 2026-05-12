#include "src/Application.h"

#include <chrono>
#include <fstream>
#include <stdexcept>
#include <thread>
#include <utility>

#include "src/HttpServer.h"
#include "src/MediaFiles.h"
#include "src/MediaScanner.h"
#include "src/SharedMediaState.h"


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
    auto nextRun = std::chrono::steady_clock::now();

    while (true) {
        writeOutputFile(scanner.scan().serialize());
        nextRun += config.interval;
        std::this_thread::sleep_until(nextRun);
    }
}

void Application::runHttpMode() {
    MediaScanner scanner(config.scanPath);
    SharedMediaState state;
    auto nextRun = std::chrono::steady_clock::now();
    
    std::jthread updater([this, &scanner, &state, &nextRun](std::stop_token stopToken) {
        while (!stopToken.stop_requested()) {
            state.set(scanner.scan().serialize());
            nextRun += config.interval;
            if (!stopToken.stop_requested())
                std::this_thread::sleep_until(nextRun);                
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
