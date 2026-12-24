/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member5_integration/ApiRoutes.cpp
 * Team Member: Member 5 — Backend Integration and User Interface
 * Module:      REST API Route Dispatcher Implementation
 * Purpose:     Handles all required SmartIndex endpoints:
 *              /api/contacts, /api/documents, /api/search, /api/search/prefix,
 *              /api/records/:id, /api/records/alphabetical, /api/history,
 *              /api/dashboard/stats, /api/dsa endpoints, /api/undo, /api/export/csv,
 *              /api/import/csv, /api/search/benchmark.
 * ============================================================================
 */

#include "ApiRoutes.h"

namespace smartindex {

ApiRoutes::ApiRoutes(RecordManager& manager) : manager_(manager) {}

HttpResponse ApiRoutes::jsonResponse(const ApiResult& result) {
    HttpResponse res;
    res.statusCode = result.statusCode;
    res.contentType = "application/json";
    res.body = result.toJson().dump(0);
    return res;
}

bool ApiRoutes::extractIdAfterPrefix(const std::string& path, const std::string& prefix, std::string& outId) {
    if (path.rfind(prefix, 0) != 0) return false;
    std::string rest = path.substr(prefix.size());
    if (rest.empty() || rest.find('/') != std::string::npos) return false;
    outId = rest;
    return true;
}

HttpResponse ApiRoutes::dispatch(const HttpRequest& req) {
    const std::string& m = req.method;
    const std::string& p = req.path;

    auto parseBody = [&]() -> std::pair<bool, JsonValue> {
        JsonValue val;
        std::string err;
        if (!JsonParser::tryParse(req.body, val, err) || !val.isObject()) {
            return {false, JsonValue::object()};
        }
        return {true, val};
    };

    // Health check
    if (m == "GET" && p == "/api/health") {
        JsonValue info = JsonValue::object();
        info.set("engine", "C++17 Native Binary");
        info.set("status", "ok");
        return jsonResponse({200, true, "SmartIndex C++17 engine healthy.", info});
    }

    // Contacts CRUD
    if (p == "/api/contacts") {
        if (m == "GET") {
            return jsonResponse(manager_.listContacts(
                req.getQuery("q"), req.getQuery("prefix"), req.getQuery("sort", "asc")));
        }
        if (m == "POST") {
            auto parsed = parseBody();
            if (!parsed.first) return jsonResponse({400, false, "Invalid JSON request body.", JsonValue::object()});
            return jsonResponse(manager_.createContact(parsed.second));
        }
        return jsonResponse({405, false, "Method not allowed.", JsonValue::object()});
    }

    std::string id;
    if (extractIdAfterPrefix(p, "/api/contacts/", id)) {
        if (m == "GET") return jsonResponse(manager_.getRecordById(id, true));
        if (m == "PUT") {
            auto parsed = parseBody();
            if (!parsed.first) return jsonResponse({400, false, "Invalid JSON request body.", JsonValue::object()});
            return jsonResponse(manager_.updateContact(id, parsed.second));
        }
        if (m == "DELETE") return jsonResponse(manager_.deleteContact(id));
        return jsonResponse({405, false, "Method not allowed.", JsonValue::object()});
    }

    // Documents CRUD
    if (p == "/api/documents") {
        if (m == "GET") {
            return jsonResponse(manager_.listDocuments(
                req.getQuery("q"), req.getQuery("prefix"), req.getQuery("sort", "asc")));
        }
        if (m == "POST") {
            auto parsed = parseBody();
            if (!parsed.first) return jsonResponse({400, false, "Invalid JSON request body.", JsonValue::object()});
            return jsonResponse(manager_.createDocument(parsed.second));
        }
        return jsonResponse({405, false, "Method not allowed.", JsonValue::object()});
    }

    if (extractIdAfterPrefix(p, "/api/documents/", id)) {
        if (m == "GET") return jsonResponse(manager_.getRecordById(id, true));
        if (m == "PUT") {
            auto parsed = parseBody();
            if (!parsed.first) return jsonResponse({400, false, "Invalid JSON request body.", JsonValue::object()});
            return jsonResponse(manager_.updateDocument(id, parsed.second));
        }
        if (m == "DELETE") return jsonResponse(manager_.deleteDocument(id));
        return jsonResponse({405, false, "Method not allowed.", JsonValue::object()});
    }

    // Search endpoints
    if (m == "GET" && p == "/api/search") {
        return jsonResponse(manager_.smartSearch(req.getQuery("q"), req.getQuery("type", "all")));
    }
    if (m == "GET" && p == "/api/search/prefix") {
        return jsonResponse(manager_.prefixSearch(req.getQuery("prefix", req.getQuery("q")), req.getQuery("type", "all")));
    }
    if (m == "GET" && p == "/api/search/benchmark") {
        return jsonResponse(manager_.benchmarkSearch(req.getQuery("q")));
    }

    // Unified record retrieval & BST ordering
    if (m == "GET" && p == "/api/records/alphabetical") {
        return jsonResponse(manager_.getAlphabeticalRecords(req.getQuery("order", "asc")));
    }
    if (extractIdAfterPrefix(p, "/api/records/", id)) {
        if (m == "GET") return jsonResponse(manager_.getRecordById(id, req.getQuery("track", "1") != "0"));
        return jsonResponse({405, false, "Method not allowed.", JsonValue::object()});
    }

    // History endpoints
    if (m == "GET" && p == "/api/history/recent") {
        size_t limit = 15;
        try { if (!req.getQuery("limit").empty()) limit = static_cast<size_t>(std::stoul(req.getQuery("limit"))); } catch (...) {}
        return jsonResponse(manager_.getRecentHistory(limit));
    }
    if (m == "GET" && p == "/api/history/frequent") {
        size_t limit = 10;
        try { if (!req.getQuery("limit").empty()) limit = static_cast<size_t>(std::stoul(req.getQuery("limit"))); } catch (...) {}
        return jsonResponse(manager_.getFrequentHistory(limit));
    }
    if (m == "DELETE" && p == "/api/history") {
        return jsonResponse(manager_.clearHistory());
    }

    // Dashboard stats
    if (m == "GET" && p == "/api/dashboard/stats") {
        return jsonResponse(manager_.getDashboardStats());
    }

    // DSA Visualizer endpoints
    if (m == "GET" && p == "/api/dsa/hashing") return jsonResponse(manager_.getHashingVisualization());
    if (m == "GET" && p == "/api/dsa/avl") return jsonResponse(manager_.getAvlVisualization());
    if (m == "GET" && p == "/api/dsa/bst") return jsonResponse(manager_.getBstVisualization());
    if (m == "GET" && p == "/api/dsa/linkedlist") return jsonResponse(manager_.getLinkedListVisualization());

    // Optional Advanced Endpoints
    if (m == "POST" && p == "/api/undo") {
        return jsonResponse(manager_.undoLastDelete());
    }
    if (m == "GET" && p == "/api/export/csv") {
        return jsonResponse(manager_.exportCsv(req.getQuery("target", "contacts")));
    }
    if (m == "POST" && p == "/api/import/csv") {
        auto parsed = parseBody();
        if (!parsed.first) return jsonResponse({400, false, "Invalid JSON body; expected { \"csv\": \"...\" }.", JsonValue::object()});
        return jsonResponse(manager_.importContactsCsv(parsed.second.getString("csv")));
    }

    return jsonResponse({404, false, "API endpoint not found: " + p, JsonValue::object()});
}

} // namespace smartindex
