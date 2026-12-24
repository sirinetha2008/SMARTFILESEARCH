/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member4_history/FileStorage.cpp
 * Team Member: Member 4 — Linked List, History and Storage
 * Module:      Persistent Local JSON File Storage Implementation
 * Algorithms:  Writes JSON atomically via temp file + rename to prevent
 *              corrupted state during crashes or sudden restarts.
 * ============================================================================
 */

#include "FileStorage.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace smartindex {

FileStorage::FileStorage(const std::string& dataDir) : dataDir_(dataDir) {
    ensureDirectory();
}

bool FileStorage::ensureDirectory() const {
    try {
        if (!fs::exists(dataDir_)) {
            fs::create_directories(dataDir_);
        }
        return true;
    } catch (...) {
        return false;
    }
}

std::string FileStorage::joinPath(const std::string& filename) const {
    fs::path p(dataDir_);
    p /= filename;
    return p.string();
}

bool FileStorage::writeFileAtomic(const std::string& filename, const std::string& content) const {
    ensureDirectory();
    std::string finalPath = joinPath(filename);
    std::string tmpPath = finalPath + ".tmp";

    std::ofstream ofs(tmpPath, std::ios::out | std::ios::trunc | std::ios::binary);
    if (!ofs.is_open()) return false;
    ofs << content;
    ofs.flush();
    bool ok = ofs.good();
    ofs.close();
    if (!ok) return false;

    std::error_code ec;
    fs::rename(tmpPath, finalPath, ec);
    if (ec) {
        fs::remove(finalPath, ec);
        ec.clear();
        fs::rename(tmpPath, finalPath, ec);
    }
    return !ec;
}

bool FileStorage::readFile(const std::string& filename, std::string& outContent) const {
    std::string path = joinPath(filename);
    std::ifstream ifs(path, std::ios::in | std::ios::binary);
    if (!ifs.is_open()) return false;
    std::ostringstream oss;
    oss << ifs.rdbuf();
    outContent = oss.str();
    return true;
}

bool FileStorage::saveContacts(const std::vector<Contact>& contacts, int nextContactSeq) const {
    JsonValue root = JsonValue::object();
    root.set("nextSeq", nextContactSeq);
    JsonValue arr = JsonValue::array();
    for (const auto& c : contacts) arr.push(c.toJson());
    root.set("contacts", arr);
    return writeFileAtomic("contacts.json", root.dump(2) + "\n");
}

bool FileStorage::loadContacts(std::vector<Contact>& outContacts, int& outNextContactSeq) const {
    outContacts.clear();
    outNextContactSeq = 1001;
    std::string raw;
    if (!readFile("contacts.json", raw) || trim(raw).empty()) return false;

    JsonValue parsed;
    std::string err;
    if (!JsonParser::tryParse(raw, parsed, err) || !parsed.isObject()) return false;

    outNextContactSeq = static_cast<int>(parsed.getNumber("nextSeq", 1001));
    if (parsed.has("contacts") && parsed.get("contacts").isArray()) {
        for (const auto& item : parsed.get("contacts").arr) {
            if (item.isObject()) {
                outContacts.push_back(Contact::fromJson(item));
            }
        }
    }
    return true;
}

bool FileStorage::saveDocuments(const std::vector<DocumentRecord>& docs, int nextDocSeq) const {
    JsonValue root = JsonValue::object();
    root.set("nextSeq", nextDocSeq);
    JsonValue arr = JsonValue::array();
    for (const auto& d : docs) arr.push(d.toJson());
    root.set("documents", arr);
    return writeFileAtomic("documents.json", root.dump(2) + "\n");
}

bool FileStorage::loadDocuments(std::vector<DocumentRecord>& outDocs, int& outNextDocSeq) const {
    outDocs.clear();
    outNextDocSeq = 2001;
    std::string raw;
    if (!readFile("documents.json", raw) || trim(raw).empty()) return false;

    JsonValue parsed;
    std::string err;
    if (!JsonParser::tryParse(raw, parsed, err) || !parsed.isObject()) return false;

    outNextDocSeq = static_cast<int>(parsed.getNumber("nextSeq", 2001));
    if (parsed.has("documents") && parsed.get("documents").isArray()) {
        for (const auto& item : parsed.get("documents").arr) {
            if (item.isObject()) {
                outDocs.push_back(DocumentRecord::fromJson(item));
            }
        }
    }
    return true;
}

bool FileStorage::saveHistory(const HistoryManager& history) const {
    return writeFileAtomic("history.json", history.toPersistenceJson().dump(2) + "\n");
}

bool FileStorage::loadHistory(HistoryManager& history) const {
    std::string raw;
    if (!readFile("history.json", raw) || trim(raw).empty()) return false;
    JsonValue parsed;
    std::string err;
    if (!JsonParser::tryParse(raw, parsed, err) || !parsed.isObject()) return false;
    history.restoreFromJson(parsed);
    return true;
}

} // namespace smartindex
