#pragma once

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
