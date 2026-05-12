#include "src/UniqueFd.h"

#include <unistd.h>


UniqueFd::UniqueFd(int fileDescriptor)
    : fd(fileDescriptor) {
}

UniqueFd::~UniqueFd() {
    reset();
}

UniqueFd::UniqueFd(UniqueFd&& other) noexcept
    : fd(other.fd) {
    other.fd = -1;
}

UniqueFd& UniqueFd::operator=(UniqueFd&& other) noexcept {
    if (this != &other) {
        reset();
        fd = other.fd;
        other.fd = -1;
    }

    return *this;
}

int UniqueFd::get() const {
    return fd;
}

UniqueFd::operator bool() const {
    return fd >= 0;
}

void UniqueFd::reset(int newFd) {
    if (fd >= 0)
        ::close(fd);

    fd = newFd;
}
