/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member3_bst/RecordOrdering.h
 * Team Member: Member 3 — BST and Ordered Record Management
 * Module:      Alphabetical Record Ordering Service
 * Algorithms:  Wraps custom BST to serve ascending, descending, and tree
 *              traversal ordering for contacts and documents.
 * ============================================================================
 */

#ifndef SMARTINDEX_RECORDORDERING_H
#define SMARTINDEX_RECORDORDERING_H

#include "BST.h"
#include "../common/Contact.h"
#include "../common/Document.h"
#include <string>
#include <vector>

namespace smartindex {

class RecordOrdering {
public:
    void indexContact(const Contact& contact);
    void removeContact(const Contact& contact);
    void updateContact(const Contact& oldContact, const Contact& newContact);

    void indexDocument(const DocumentRecord& doc);
    void removeDocument(const DocumentRecord& doc);
    void updateDocument(const DocumentRecord& oldDoc, const DocumentRecord& newDoc);

    std::vector<std::string> getAlphabeticalIds(bool descending = false) const;
    std::vector<std::string> getPreorderIds() const;
    std::vector<std::string> getPostorderIds() const;

    bool isValid() const { return bst_.isValidBST(); }
    int treeHeight() const { return bst_.height(); }
    void clear() { bst_.clear(); }

    JsonValue toVisualizationJson() const;

private:
    BST bst_;
};

} // namespace smartindex

#endif // SMARTINDEX_RECORDORDERING_H
