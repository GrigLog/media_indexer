#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

#include "src/SharedMediaState.h"
#include "src/UniqueFd.h"


/** 
 * This class is fairly low-level, it only uses Linux socket syscalls.
 * It doesn't fully implement the HTTP protocol, only some parts of it 
 * that are required by the task specification.
*/
class HttpServer {
    const SharedMediaState& state;
    const std::uint16_t port;

public:
    HttpServer(const SharedMediaState& state, std::uint16_t port);

    void run() const;

protected:
    static std::runtime_error errnoError(std::string_view action);

    static void sendBytes(int clientFd, std::string_view content);
    static std::string receiveBytes(int clientFd);
    static void sendHttpResponse(int fdclientFd, std::string_view status, std::string_view contentType, std::string_view body);
    //todo: static HttpRequest receiveHttpRequest(int clientFd);

    void handleClient(int clientFd) const;
    UniqueFd createServerSocket() const;
};
