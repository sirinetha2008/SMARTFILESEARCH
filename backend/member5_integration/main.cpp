/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member5_integration/main.cpp
 * Team Member: Member 5 — Backend Integration and User Interface
 * Module:      C++17 REST API Server Entry Point
 * Purpose:     Launches SmartIndex backed by custom Hash Table, AVL Tree, BST,
 *              Doubly Linked List, Max-Heap, Undo Stack, and JSON persistence.
 *              Builds with Crow when SMARTINDEX_USE_CROW is defined via CMake,
 *              or with the built-in POSIX HTTP adapter when compiled standalone.
 * ============================================================================
 */

#include "ApiRoutes.h"
#include "RecordManager.h"
#include <cstdlib>
#include <iostream>
#include <string>

#ifdef SMARTINDEX_USE_CROW
#include "crow.h"
#endif

int main(int argc, char* argv[]) {
    int port = 8080;
    std::string dataDir = "data";

    if (const char* envPort = std::getenv("SMARTINDEX_PORT")) {
        try { port = std::stoi(envPort); } catch (...) {}
    }
    if (const char* envData = std::getenv("SMARTINDEX_DATA_DIR")) {
        dataDir = envData;
    }

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--port" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "--data" && i + 1 < argc) {
            dataDir = argv[++i];
        }
    }

    smartindex::RecordManager manager(dataDir, true);
    smartindex::ApiRoutes routes(manager);

#ifdef SMARTINDEX_USE_CROW
    crow::SimpleApp app;

    auto handle = [&](const crow::request& req, const std::string& path, const std::string& method) {
        smartindex::HttpRequest hreq;
        hreq.method = method;
        hreq.path = path;
        hreq.body = req.body;
        for (const auto& k : req.url_params.keys()) {
            const char* v = req.url_params.get(k);
            hreq.queryParams.emplace_back(k, v ? v : "");
        }
        smartindex::HttpResponse hres = routes.dispatch(hreq);
        crow::response res(hres.statusCode, hres.body);
        res.set_header("Content-Type", "application/json; charset=utf-8");
        return res;
    };

    CROW_ROUTE(app, "/api/<path>").methods(
        crow::HTTPMethod::Get, crow::HTTPMethod::Post,
        crow::HTTPMethod::Put, crow::HTTPMethod::Delete, crow::HTTPMethod::Options)(
        [&](const crow::request& req, std::string path) {
            std::string method = crow::method_name(req.method);
            return handle(req, "/api/" + path, method);
        });

    std::cout << "SmartIndex Crow REST server starting on port " << port << "..." << std::endl;
    app.port(port).multithreaded().run();
    return 0;
#else
    smartindex::SimpleHttpServer server;
    server.setHandler([&](const smartindex::HttpRequest& req) {
        return routes.dispatch(req);
    });
    return server.listen("127.0.0.1", port);
#endif
}
