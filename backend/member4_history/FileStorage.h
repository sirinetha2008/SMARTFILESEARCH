/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member4_history/FileStorage.h
 * Team Member: Member 4 — Linked List, History and Storage
 * Module:      Persistent Local JSON File Storage
 * Algorithms:  Atomic file save/load using custom JsonUtil serializer to
 *              persist contacts.json, documents.json, and history.json.
 * ============================================================================
 */

#ifndef SMARTINDEX_FILESTORAGE_H
#define SMARTINDEX_FILESTORAGE_H

#include "../common/Contact.h"
#include "../common/Document.h"
#include "HistoryManager.h"
#include <string>
#include <vector>

namespace smartindex {

class FileStorage {
public:
    explicit FileStorage(const std::string& dataDir = "data");

    bool ensureDirectory() const;

    bool saveContacts(const std::vector<Contact>& contacts, int nextContactSeq) const;
    bool loadContacts(std::vector<Contact>& outContacts, int& outNextContactSeq) const;

    bool saveDocuments(const std::vector<DocumentRecord>& docs, int nextDocSeq) const;
    bool loadDocuments(std::vector<DocumentRecord>& outDocs, int& outNextDocSeq) const;

    bool saveHistory(const HistoryManager& history) const;
    bool loadHistory(HistoryManager& history) const;

    std::string dataDirectory() const { return dataDir_; }

private:
    std::string dataDir_;

    bool writeFileAtomic(const std::string& filename, const std::string& content) const;
    bool readFile(const std::string& filename, std::string& outContent) const;
    std::string joinPath(const std::string& filename) const;
};

} // namespace smartindex

#endif // SMARTINDEX_FILESTORAGE_H
