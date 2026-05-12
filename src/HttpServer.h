#pragma once

#include <cstdint>
#include <mutex>
#include <string>


class SharedMediaState {
    mutable std::mutex mutex;
    std::string json = "{\"audio\":[],\"video\":[],\"images\":[]}\n";

public:
    SharedMediaState() = default;

    std::string get() const;
    void set(std::string json);
};

class HttpServer {
    const SharedMediaState& state;
    std::uint16_t port;

public:
    HttpServer(const SharedMediaState& state, std::uint16_t port);

    void run() const;
};
