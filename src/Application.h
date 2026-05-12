#pragma once

#include "src/AppConfig.h"

#include <chrono>
#include <string>


class Application {
    const AppConfig config;

public:
    explicit Application(AppConfig config);
    void run();

protected:
    void runFileMode();
    void runHttpMode();
    void writeOutputFile(std::string content);
};
