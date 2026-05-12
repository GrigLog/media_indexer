#pragma once

#include <cstdint>

#include "src/SharedMediaState.h"

class HttpServer {
    const SharedMediaState& state;
    std::uint16_t port;

public:
    HttpServer(const SharedMediaState& state, std::uint16_t port);

    void run() const;
};
