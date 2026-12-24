/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member5_integration/ApiRoutes.h
 * Team Member: Member 5 — Backend Integration and User Interface
 * Module:      REST API Route Dispatcher
 * Purpose:     Maps all 20+ REST endpoints to RecordManager operations with
 *              consistent JSON envelopes and HTTP status codes.
 * ============================================================================
 */

#ifndef SMARTINDEX_APIROUTES_H
#define SMARTINDEX_APIROUTES_H

#include "HttpServer.h"
#include "RecordManager.h"

namespace smartindex {

class ApiRoutes {
public:
    explicit ApiRoutes(RecordManager& manager);

    HttpResponse dispatch(const HttpRequest& req);

private:
    RecordManager& manager_;

    static HttpResponse jsonResponse(const ApiResult& result);
    static bool extractIdAfterPrefix(const std::string& path, const std::string& prefix, std::string& outId);
};

} // namespace smartindex

#endif // SMARTINDEX_APIROUTES_H
