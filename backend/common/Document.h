/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/common/Document.h
 * Team:        Group 10, Aurora University (Shared Common Model)
 * Purpose:     Document metadata data structure with JSON serialization.
 * Algorithms:  Plain data model managing metadata without file uploads.
 * ============================================================================
 */

#ifndef SMARTINDEX_DOCUMENT_H
#define SMARTINDEX_DOCUMENT_H

#include "Record.h"
#include "JsonUtil.h"
#include <vector>

namespace smartindex {

struct DocumentRecord {
    std::string id;
    std::string documentName;
    std::string fileType;
    double fileSizeKb = 0.0;
    std::string filePath;
    std::string category;
    std::vector<std::string> tags;
    std::string createdAt;
    std::string updatedAt;
    int accessCount = 0;

    std::string normalizedName() const { return normalizeName(documentName); }

    JsonValue toJson() const {
        JsonValue obj = JsonValue::object();
        obj.set("id", id);
        obj.set("type", "document");
        obj.set("documentName", documentName);
        obj.set("name", documentName);
        obj.set("fileType", fileType);
        obj.set("fileSize", fileSizeKb);
        obj.set("fileSizeKb", fileSizeKb);
        obj.set("filePath", filePath);
        obj.set("category", category);
        JsonValue tagsArr = JsonValue::array();
        for (const auto& t : tags) {
            tagsArr.push(JsonValue(t));
        }
        obj.set("tags", tagsArr);
        obj.set("createdAt", createdAt);
        obj.set("updatedAt", updatedAt);
        obj.set("accessCount", accessCount);
        return obj;
    }

    static DocumentRecord fromJson(const JsonValue& obj) {
        DocumentRecord d;
        d.id = obj.getString("id");
        d.documentName = obj.getString("documentName", obj.getString("name"));
        d.fileType = obj.getString("fileType", "PDF");
        d.fileSizeKb = obj.getNumber("fileSizeKb", obj.getNumber("fileSize", 0.0));
        d.filePath = obj.getString("filePath");
        d.category = obj.getString("category", "General");
        if (obj.has("tags") && obj.get("tags").isArray()) {
            for (const auto& item : obj.get("tags").arr) {
                if (item.isString()) {
                    std::string tag = trim(item.str);
                    if (!tag.empty()) d.tags.push_back(tag);
                }
            }
        }
        d.createdAt = obj.getString("createdAt");
        d.updatedAt = obj.getString("updatedAt");
        d.accessCount = static_cast<int>(obj.getNumber("accessCount", 0));
        return d;
    }
};

} // namespace smartindex

#endif // SMARTINDEX_DOCUMENT_H
