#pragma once

#include <mutex>
#include <string>


/** It's shared between Application (that scans filesystem and writes to the state) 
 * and HttpServer (that reads the state on demand) */
class SharedMediaState {
    mutable std::mutex mutex;
    std::string json = "{\"audio\":[],\"video\":[],\"images\":[]}\n";

public:
    SharedMediaState() = default;

    std::string get() const;
    void set(std::string json);
};
