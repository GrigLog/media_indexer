#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

#include "src/SharedMediaState.h"
#include "src/UniqueFd.h"


struct HttpRequest {
    std::string method;
    std::string target;
    std::string version;
};

struct HttpResponse {
    std::string status;
    std::string contentType;
    std::string body;
};

/** 
 * This class is fairly low-level, it only uses Linux socket syscalls.
 * It doesn't fully implement the HTTP protocol, only some parts of it 
 * that are required by the task specification.
 * It cannot serve more than 1 client at once (as it wasn't required either).
*/
class HttpServer {
    const SharedMediaState& state;
    const std::uint16_t port;

public:
    HttpServer(const SharedMediaState& state, std::uint16_t port);

    void run() const;

protected:
    static void sendBytes(int clientFd, std::string_view content);
    static std::string receiveBytes(int clientFd);

    static void sendHttpResponse(int fdclientFd, HttpResponse response);
    static HttpRequest receiveHttpRequest(int clientFd);

    void handleClient(int clientFd) const;
    UniqueFd createServerSocket() const;
};
