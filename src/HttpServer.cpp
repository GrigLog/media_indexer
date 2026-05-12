#include "src/HttpServer.h"

#include <array>
#include <cerrno>
#include <cstring>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>


class UniqueFd {
    int fd = -1;

public:
    UniqueFd() = default;
    explicit UniqueFd(int fd)
        : fd(fd) {
    }
    ~UniqueFd() {
        reset();
    }

    UniqueFd(const UniqueFd&) = delete;
    UniqueFd& operator=(const UniqueFd&) = delete;

    UniqueFd(UniqueFd&& other) noexcept
        : fd(other.fd) {
        other.fd = -1;
    }

    UniqueFd& operator=(UniqueFd&& other) noexcept {
        if(this != &other) {
            reset();
            fd = other.fd;
            other.fd = -1;
        }

        return *this;
    }

    int get() const {
        return fd;
    }

    explicit operator bool() const {
        return fd >= 0;
    }

    void reset(int newFd = -1) {
        if(fd >= 0)
            ::close(fd);

        fd = newFd;
    }
};

static std::runtime_error errnoError(std::string_view action) {
    return std::runtime_error(std::string(action) + ": " + std::strerror(errno));
}

static void sendAll(int fd, std::string_view content) {
    while(!content.empty()) {
        const auto sent = ::send(fd, content.data(), content.size(), MSG_NOSIGNAL);

        if(sent < 0 && errno == EINTR)
            continue;

        if(sent < 0)
            throw errnoError("failed to send HTTP response");

        content.remove_prefix(static_cast<std::size_t>(sent));
    }
}

static std::string readRequest(int fd) {
    std::array<char, 4096> buffer{};
    std::string request;

    while(request.find("\r\n\r\n") == std::string::npos && request.size() < 8192) {
        const auto received = ::recv(fd, buffer.data(), buffer.size(), 0);

        if(received < 0 && errno == EINTR)
            continue;

        if(received <= 0)
            break;

        request.append(buffer.data(), static_cast<std::size_t>(received));
    }

    return request;
}

static std::string firstRequestLine(const std::string& request) {
    const auto lineEnd = request.find("\r\n");
    auto line = request.substr(0, lineEnd);

    if(!line.empty() && line.back() == '\r')
        line.pop_back();

    return line;
}

static void sendResponse(int fd, std::string_view status, std::string_view contentType, std::string_view body) {
    std::ostringstream headers;
    headers << "HTTP/1.1 " << status << "\r\n"
            << "Content-Type: " << contentType << "\r\n"
            << "Content-Length: " << body.size() << "\r\n"
            << "Connection: close\r\n"
            << "\r\n";

    sendAll(fd, headers.str());
    sendAll(fd, body);
}

static void handleClient(int clientFd, const SharedMediaState& state) {
    std::istringstream requestLine(firstRequestLine(readRequest(clientFd)));
    std::string method;
    std::string target;
    std::string version;

    requestLine >> method >> target >> version;

    if(method == "GET" && target == "/media_files") {
        const auto body = state.get();
        sendResponse(clientFd, "200 OK", "application/json", body);
        return;
    }

    if(method != "GET") {
        sendResponse(clientFd, "405 Method Not Allowed", "text/plain; charset=utf-8", "method not allowed\n");
        return;
    }

    sendResponse(clientFd, "404 Not Found", "text/plain; charset=utf-8", "not found\n");
}

static UniqueFd createServerSocket(std::uint16_t port) {
    UniqueFd serverFd(::socket(AF_INET, SOCK_STREAM, 0));

    if(!serverFd)
        throw errnoError("failed to create server socket");

    const int reuseAddress = 1;
    if(::setsockopt(serverFd.get(), SOL_SOCKET, SO_REUSEADDR, &reuseAddress, sizeof(reuseAddress)) < 0)
        throw errnoError("failed to configure server socket");

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);

    if(::inet_pton(AF_INET, "127.0.0.1", &address.sin_addr) != 1)
        throw std::runtime_error("failed to configure listen address");

    if(::bind(serverFd.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
        throw errnoError("failed to bind server socket");

    if(::listen(serverFd.get(), SOMAXCONN) < 0)
        throw errnoError("failed to listen on server socket");

    return serverFd;
}

std::string SharedMediaState::get() const {
    std::scoped_lock lock(mutex);
    return json;
}

void SharedMediaState::set(std::string json) {
    std::scoped_lock lock(mutex);
    this->json = std::move(json);
}

HttpServer::HttpServer(const SharedMediaState& state, std::uint16_t port)
    : state(state)
    , port(port) {
}

void HttpServer::run() const {
    const auto serverFd = createServerSocket(port);

    for(;;) {
        sockaddr_in clientAddress{};
        socklen_t clientAddressSize = sizeof(clientAddress);
        UniqueFd clientFd(::accept(serverFd.get(), reinterpret_cast<sockaddr*>(&clientAddress), &clientAddressSize));

        if(!clientFd && errno == EINTR)
            continue;

        if(!clientFd)
            throw errnoError("failed to accept HTTP client");

        handleClient(clientFd.get(), state);
    }
}
