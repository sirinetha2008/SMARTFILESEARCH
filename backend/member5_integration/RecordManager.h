/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member5_integration/RecordManager.h
 * Team Member: Member 5 — Backend Integration and User Interface
 * Module:      Central Record Management & Multi-Index Integration Service
 * Algorithms:  Integrates HashTable/ExactSearch (M1), AVLTree/SmartSearch (M2),
 *              BST/RecordOrdering (M3), DoublyLinkedList/HistoryManager/
 *              FileStorage (M4), plus custom Stack for Undo Deletion and
 *              real linear-vs-indexed performance benchmarking.
 * ============================================================================
 */

#ifndef SMARTINDEX_RECORDMANAGER_H
#define SMARTINDEX_RECORDMANAGER_H

#include "../common/Contact.h"
#include "../common/Document.h"
#include "../member1_hashing/ExactSearch.h"
#include "../member2_avl/SmartSearch.h"
#include "../member3_bst/RecordOrdering.h"
#include "../member4_history/FileStorage.h"
#include "../member4_history/HistoryManager.h"
#include <mutex>
#include <string>
#include <vector>

namespace smartindex {

struct ApiResult {
    int statusCode = 200;
    bool success = true;
    std::string message;
    JsonValue data = JsonValue::object();

    JsonValue toJson() const {
        JsonValue root = JsonValue::object();
        root.set("success", success);
        if (!message.empty()) root.set("message", message);
        root.set("data", data);
        return root;
    }
};

/**
 * Custom singly-linked Stack for Undo Delete operations (LIFO, O(1) push/pop).
 */
struct DeletedRecordSnapshot {
    RecordType type = RecordType::Contact;
    Contact contact;
    DocumentRecord document;
    std::string deletedAt;
    DeletedRecordSnapshot* next = nullptr;
};

class UndoStack {
public:
    explicit UndoStack(size_t maxSize = 20) : top_(nullptr), size_(0), maxSize_(maxSize) {}
    ~UndoStack() { clear(); }

    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    void push(const Contact& c);
    void push(const DocumentRecord& d);
    bool pop(DeletedRecordSnapshot& out);
    bool empty() const { return top_ == nullptr; }
    size_t size() const { return size_; }
    void clear();
    JsonValue peekListJson() const;

private:
    DeletedRecordSnapshot* top_;
    size_t size_;
    size_t maxSize_;

    void enforceLimit();
};

class RecordManager {
public:
    explicit RecordManager(const std::string& dataDir = "data", bool seedIfEmpty = true);

    // Contact CRUD
    ApiResult listContacts(const std::string& query = "", const std::string& prefix = "", const std::string& sort = "asc");
    ApiResult createContact(const JsonValue& body);
    ApiResult updateContact(const std::string& id, const JsonValue& body);
    ApiResult deleteContact(const std::string& id);

    // Document CRUD
    ApiResult listDocuments(const std::string& query = "", const std::string& prefix = "", const std::string& sort = "asc");
    ApiResult createDocument(const JsonValue& body);
    ApiResult updateDocument(const std::string& id, const JsonValue& body);
    ApiResult deleteDocument(const std::string& id);

    // Unified search & retrieval
    ApiResult smartSearch(const std::string& query, const std::string& typeFilter = "all");
    ApiResult prefixSearch(const std::string& prefix, const std::string& typeFilter = "all");
    ApiResult getRecordById(const std::string& id, bool recordAccessFlag = true);
    ApiResult getAlphabeticalRecords(const std::string& order = "asc");

    // History & analytics
    ApiResult getRecentHistory(size_t limit = 15);
    ApiResult getFrequentHistory(size_t limit = 10);
    ApiResult clearHistory();
    ApiResult getDashboardStats();

    // DSA visualization endpoints (backed by actual in-memory structures)
    ApiResult getHashingVisualization();
    ApiResult getAvlVisualization();
    ApiResult getBstVisualization();
    ApiResult getLinkedListVisualization();

    // Optional advanced features
    ApiResult undoLastDelete();
    ApiResult benchmarkSearch(const std::string& query);
    ApiResult exportCsv(const std::string& target = "contacts");
    ApiResult importContactsCsv(const std::string& csvText);

    // Persistence helpers
    void rebuildAllIndexes();
    void saveAll();

    // Used in unit tests
    size_t contactCount() const;
    size_t documentCount() const;

private:
    mutable std::mutex mutex_;
    std::vector<Contact> contacts_;
    std::vector<DocumentRecord> documents_;
    int nextContactSeq_ = 1001;
    int nextDocSeq_ = 2001;

    ExactSearch exactSearch_;       // Member 1
    SmartSearch smartSearch_;       // Member 2
    RecordOrdering recordOrdering_; // Member 3
    HistoryManager history_;        // Member 4
    FileStorage storage_;           // Member 4
    UndoStack undoStack_;           // Member 5 (optional Stack feature)

    // Live operation counters
    long long totalSearches_ = 0;
    long long totalOperations_ = 0;
    long long duplicateBlocks_ = 0;
    double lastSearchMicros_ = 0.0;
    std::string lastSearchStructure_ = "Hash Table";

    int findContactVectorIndex(const std::string& id) const;
    int findDocumentVectorIndex(const std::string& id) const;
    JsonValue buildRecordJsonById(const std::string& id) const;

    bool validateContactInput(const std::string& fullName, const std::string& phone, const std::string& email, std::string& err) const;
    bool validateDocumentInput(const std::string& docName, const std::string& fileType, double sizeKb, std::string& err) const;
    bool isValidEmailFormat(const std::string& email) const;

    std::string generateContactId();
    std::string generateDocumentId();
    void seedSampleData();
    void pushUniqueId(std::vector<std::string>& dest, const std::string& id) const;
    std::string csvEscape(const std::string& val) const;
    std::vector<std::string> parseCsvLine(const std::string& line) const;
};

} // namespace smartindex

#endif // SMARTINDEX_RECORDMANAGER_H
