/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member1_hashing/ExactSearch.h
 * Team Member: Member 1 — Hashing and Exact Search
 * Module:      Multi-Index Exact Lookup & Duplicate Detection Service
 * Algorithms:  Three separate custom hash tables indexing unique ID, normalized
 *              phone number, and normalized email address in O(1) average time.
 * ============================================================================
 */

#ifndef SMARTINDEX_EXACTSEARCH_H
#define SMARTINDEX_EXACTSEARCH_H

#include "HashTable.h"
#include "../common/Contact.h"
#include "../common/Document.h"
#include <string>

namespace smartindex {

struct DuplicateCheckResult {
    bool isDuplicate = false;
    std::string field;          // "phone" or "email" or "both"
    std::string existingId;
    std::string message;
};

class ExactSearch {
public:
    explicit ExactSearch(size_t initialCapacity = 19);

    // Indexing contacts (ID, normalized phone, normalized email)
    void indexContact(const Contact& contact);
    void removeContact(const Contact& contact);
    void updateContact(const Contact& oldContact, const Contact& newContact);

    // Indexing documents (ID only)
    void indexDocument(const DocumentRecord& doc);
    void removeDocument(const DocumentRecord& doc);

    // Exact searches (O(1) average)
    bool findById(const std::string& id, std::string& outRecordId) const;
    bool findByPhone(const std::string& phone, std::string& outRecordId) const;
    bool findByEmail(const std::string& email, std::string& outRecordId) const;

    // Duplicate detection (optionally ignoring a specific record ID during update)
    DuplicateCheckResult checkDuplicate(const std::string& phone,
                                        const std::string& email,
                                        const std::string& excludeId = "") const;

    void clear();

    size_t totalIndexedIds() const { return idTable_.size(); }
    size_t totalIndexedPhones() const { return phoneTable_.size(); }
    size_t totalIndexedEmails() const { return emailTable_.size(); }

    JsonValue toVisualizationJson() const;
    JsonValue getSummaryStatsJson() const;

private:
    HashTable idTable_;
    HashTable phoneTable_;
    HashTable emailTable_;
};

} // namespace smartindex

#endif // SMARTINDEX_EXACTSEARCH_H
