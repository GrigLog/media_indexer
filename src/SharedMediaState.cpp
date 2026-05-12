#include "src/SharedMediaState.h"

#include <utility>


std::string SharedMediaState::get() const {
    std::scoped_lock lock(mutex);
    return json;
}

void SharedMediaState::set(std::string json) {
    std::scoped_lock lock(mutex);
    this->json = std::move(json);
}
