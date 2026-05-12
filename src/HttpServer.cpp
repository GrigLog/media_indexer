#include "src/HttpServer.h"

#include <array>
#include <cerrno>
#include <cstring>
#include <sstream>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include "HttpServer.h"


std::runtime_error errnoError(std::string_view action) {
    return std::runtime_error(std::string(action) + ": " + std::strerror(errno));
}

HttpServer::HttpServer(const SharedMediaState& state, std::uint16_t port)
    : state(state)
    , port(port) {
}

void HttpServer::run() const {
    const UniqueFd serverFd = createServerSocket();

    while (true) {
        sockaddr_in clientAddress{};
        socklen_t clientAddressSize = sizeof(clientAddress);

        UniqueFd clientFd(::accept(serverFd.get(), reinterpret_cast<sockaddr*>(&clientAddress), &clientAddressSize));
        if (!clientFd && errno == EINTR)
            continue;
        if (!clientFd)
            throw ::errnoError("failed to accept HTTP client");

        handleClient(clientFd.get());
    }
}

void HttpServer::sendBytes(int clientFd, std::string_view content) {
    while (!content.empty()) {
        ssize_t sent = ::send(clientFd, content.data(), content.size(), MSG_NOSIGNAL);
        if (sent < 0 && errno == EINTR)
            continue;
        if (sent < 0)
            throw ::errnoError("failed to send HTTP response");
        content.remove_prefix(static_cast<std::size_t>(sent));
    }
}

std::string HttpServer::receiveBytes(int clientFd) {
    std::array<char, 4096> buffer{};
    std::string request;

    while (request.find("\r\n\r\n") == std::string::npos && request.size() < 8192) {
        ssize_t received = ::recv(clientFd, buffer.data(), buffer.size(), 0);
        if (received < 0 && errno == EINTR)
            continue;
        if (received <= 0)
            break;
        request.append(buffer.data(), static_cast<std::size_t>(received));
    }

    return request;
}

void HttpServer::sendHttpResponse(int clientFd, HttpResponse response) {
    std::ostringstream headers;
    headers << "HTTP/1.1 " << response.status << "\r\n"
            << "Content-Type: " << response.contentType << "\r\n"
            << "Content-Length: " << response.body.size() << "\r\n"
            << "Connection: close\r\n"
            << "\r\n";
    sendBytes(clientFd, headers.str());
    sendBytes(clientFd, response.body);
}

HttpRequest HttpServer::receiveHttpRequest(int clientFd) {
    std::string message = receiveBytes(clientFd);

    size_t lineEnd = message.find("\r\n");
    std::string line = message.substr(0, lineEnd);
    if (!line.empty() && line.back() == '\r')
        line.pop_back();

    std::istringstream requestLineStream(line);
    HttpRequest request;

    requestLineStream >> request.method >> request.target >> request.version;
    return request;
}

void HttpServer::handleClient(int clientFd) const {
    HttpRequest request = receiveHttpRequest(clientFd);
    HttpResponse response;
    if (request.method == "GET" && request.target == "/media_files") {
        response = {"200 OK", "application/json", state.get()};
    } else if (request.method != "GET") {
        response = {"405 Method Not Allowed", "text/plain; charset=utf-8", "method not allowed\n"};
    } else {
        response = {"404 Not Found", "text/plain; charset=utf-8", "not found\n"};
    }
    sendHttpResponse(clientFd, response);
}

UniqueFd HttpServer::createServerSocket() const {
    UniqueFd serverFd(::socket(AF_INET, SOCK_STREAM, 0));
    if (!serverFd)
        throw ::errnoError("failed to create server socket");

    const int reuseAddress = 1;
    if (::setsockopt(serverFd.get(), SOL_SOCKET, SO_REUSEADDR, &reuseAddress, sizeof(reuseAddress)) < 0)
        throw ::errnoError("failed to configure server socket");

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    if (::inet_pton(AF_INET, "127.0.0.1", &address.sin_addr) != 1)
        throw std::runtime_error("failed to configure listen address");
    if (::bind(serverFd.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
        throw ::errnoError("failed to bind server socket");
    if (::listen(serverFd.get(), SOMAXCONN) < 0)
        throw ::errnoError("failed to listen on server socket");

    return serverFd;
}
