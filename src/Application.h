#pragma once

#include "src/AppConfig.h"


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
