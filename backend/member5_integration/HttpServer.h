/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member5_integration/HttpServer.h
 * Team Member: Member 5 — Backend Integration and User Interface
 * Module:      Lightweight Built-in POSIX/C++17 HTTP/1.1 Server Adapter
 * Purpose:     Allows the exact C++17 SmartIndex backend to run standalone in
 *              environments where Crow/Asio headers are not pre-installed, while
 *              CMakeLists.txt supports full Crow REST API builds locally.
 * ============================================================================
 */

#ifndef SMARTINDEX_HTTPSERVER_H
#define SMARTINDEX_HTTPSERVER_H

#include <arpa/inet.h>
#include <cctype>
#include <csignal>
#include <cstring>
#include <functional>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <utility>
#include <vector>

namespace smartindex {

struct HttpRequest {
    std::string method;
    std::string path;
    std::vector<std::pair<std::string, std::string>> queryParams;
    std::string body;

    std::string getQuery(const std::string& key, const std::string& fallback = "") const {
        for (const auto& kv : queryParams) {
            if (kv.first == key) return kv.second;
        }
        return fallback;
    }
};

struct HttpResponse {
    int statusCode = 200;
    std::string contentType = "application/json";
    std::string body;
};

class SimpleHttpServer {
public:
    using Handler = std::function<HttpResponse(const HttpRequest&)>;

    void setHandler(Handler h) { handler_ = std::move(h); }

    static std::string urlDecode(const std::string& src) {
        std::string out;
        out.reserve(src.size());
        for (size_t i = 0; i < src.size(); ++i) {
            if (src[i] == '+') {
                out.push_back(' ');
            } else if (src[i] == '%' && i + 2 < src.size() &&
                       std::isxdigit(static_cast<unsigned char>(src[i + 1])) &&
                       std::isxdigit(static_cast<unsigned char>(src[i + 2]))) {
                int hex = std::stoi(src.substr(i + 1, 2), nullptr, 16);
                out.push_back(static_cast<char>(hex));
                i += 2;
            } else {
                out.push_back(src[i]);
            }
        }
        return out;
    }

    int listen(const std::string& host, int port) {
        int serverFd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (serverFd < 0) {
            std::cerr << "Failed to create socket\n";
            return 1;
        }
        int opt = 1;
        ::setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(static_cast<uint16_t>(port));
        ::inet_pton(AF_INET, host.c_str(), &addr.sin_addr);

        if (::bind(serverFd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
            std::cerr << "Failed to bind port " << port << "\n";
            ::close(serverFd);
            return 1;
        }

        if (::listen(serverFd, 64) < 0) {
            std::cerr << "Failed to listen on port " << port << "\n";
            ::close(serverFd);
            return 1;
        }

        std::cout << "SmartIndex C++17 server listening on http://" << host << ":" << port << std::endl;

        while (true) {
            sockaddr_in clientAddr{};
            socklen_t clientLen = sizeof(clientAddr);
            int clientFd = ::accept(serverFd, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);
            if (clientFd < 0) continue;

            std::thread(&SimpleHttpServer::handleClient, this, clientFd).detach();
        }

        ::close(serverFd);
        return 0;
    }

private:
    Handler handler_;

    static std::string statusText(int code) {
        switch (code) {
            case 200: return "OK";
            case 201: return "Created";
            case 204: return "No Content";
            case 400: return "Bad Request";
            case 404: return "Not Found";
            case 405: return "Method Not Allowed";
            case 409: return "Conflict";
            default: return "Internal Server Error";
        }
    }

    static bool readExactRequest(int fd, std::string& rawOut) {
        rawOut.clear();
        char buf[8192];
        size_t headerEnd = std::string::npos;
        size_t contentLength = 0;

        while (true) {
            ssize_t n = ::recv(fd, buf, sizeof(buf), 0);
            if (n <= 0) break;
            rawOut.append(buf, static_cast<size_t>(n));
            if (rawOut.size() > 2 * 1024 * 1024) return false; // 2MB request cap

            if (headerEnd == std::string::npos) {
                headerEnd = rawOut.find("\r\n\r\n");
                if (headerEnd != std::string::npos) {
                    std::string headersLower = rawOut.substr(0, headerEnd);
                    for (char& ch : headersLower) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
                    size_t clPos = headersLower.find("content-length:");
                    if (clPos != std::string::npos) {
                        size_t lineEnd = headersLower.find("\r\n", clPos);
                        std::string numStr = headersLower.substr(clPos + 15, lineEnd == std::string::npos ? std::string::npos : lineEnd - (clPos + 15));
                        try { contentLength = static_cast<size_t>(std::stoul(numStr)); } catch (...) { contentLength = 0; }
                    }
                }
            }

            if (headerEnd != std::string::npos) {
                size_t bodyRead = rawOut.size() - (headerEnd + 4);
                if (bodyRead >= contentLength) break;
            }
        }
        return headerEnd != std::string::npos;
    }

    static HttpRequest parseRequest(const std::string& raw) {
        HttpRequest req;
        size_t headerEnd = raw.find("\r\n\r\n");
        std::string head = raw.substr(0, headerEnd);
        req.body = raw.substr(headerEnd + 4);

        size_t lineEnd = head.find("\r\n");
        std::string reqLine = head.substr(0, lineEnd);
        std::istringstream iss(reqLine);
        std::string target;
        iss >> req.method >> target;

        size_t qPos = target.find('?');
        if (qPos != std::string::npos) {
            req.path = urlDecode(target.substr(0, qPos));
            std::string qs = target.substr(qPos + 1);
            std::istringstream qss(qs);
            std::string pair;
            while (std::getline(qss, pair, '&')) {
                if (pair.empty()) continue;
                size_t eq = pair.find('=');
                if (eq == std::string::npos) {
                    req.queryParams.emplace_back(urlDecode(pair), "");
                } else {
                    req.queryParams.emplace_back(urlDecode(pair.substr(0, eq)), urlDecode(pair.substr(eq + 1)));
                }
            }
        } else {
            req.path = urlDecode(target);
        }
        return req;
    }

    void handleClient(int fd) {
        std::string raw;
        if (!readExactRequest(fd, raw)) {
            ::close(fd);
            return;
        }
        HttpRequest req = parseRequest(raw);
        HttpResponse res;

        if (req.method == "OPTIONS") {
            res.statusCode = 204;
            res.body = "";
        } else if (handler_) {
            try {
                res = handler_(req);
            } catch (const std::exception& e) {
                res.statusCode = 500;
                res.body = "{\"success\":false,\"message\":\"Internal server error\"}";
                std::cerr << "Request handler error: " << e.what() << std::endl;
            }
        } else {
            res.statusCode = 404;
            res.body = "{\"success\":false,\"message\":\"Not found\"}";
        }

        std::ostringstream out;
        out << "HTTP/1.1 " << res.statusCode << " " << statusText(res.statusCode) << "\r\n"
            << "Content-Type: " << res.contentType << "; charset=utf-8\r\n"
            << "Content-Length: " << res.body.size() << "\r\n"
            << "X-Content-Type-Options: nosniff\r\n"
            << "Connection: close\r\n\r\n"
            << res.body;
        std::string wire = out.str();
        size_t sent = 0;
        while (sent < wire.size()) {
            ssize_t n = ::send(fd, wire.data() + sent, wire.size() - sent, MSG_NOSIGNAL);
            if (n <= 0) break;
            sent += static_cast<size_t>(n);
        }
        ::close(fd);
    }
};

} // namespace smartindex

#endif // SMARTINDEX_HTTPSERVER_H
