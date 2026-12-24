/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member2_avl/SmartSearch.h
 * Team Member: Member 2 — AVL Tree and Smart Search
 * Module:      Case-Insensitive Name & Prefix Smart Search Engine
 * Algorithms:  AVL Tree indexing wrapper normalizing contact/document names
 *              for O(log n + k) exact and prefix range search.
 * ============================================================================
 */

#ifndef SMARTINDEX_SMARTSEARCH_H
#define SMARTINDEX_SMARTSEARCH_H

#include "AVLTree.h"
#include "../common/Contact.h"
#include "../common/Document.h"
#include <string>
#include <vector>

namespace smartindex {

class SmartSearch {
public:
    void indexContact(const Contact& contact);
    void removeContact(const Contact& contact);
    void updateContact(const Contact& oldContact, const Contact& newContact);

    void indexDocument(const DocumentRecord& doc);
    void removeDocument(const DocumentRecord& doc);
    void updateDocument(const DocumentRecord& oldDoc, const DocumentRecord& newDoc);

    std::vector<std::string> searchExactName(const std::string& name) const;
    std::vector<std::string> searchByPrefix(const std::string& prefix) const;

    void clear();

    int treeHeight() const { return tree_.height(); }
    size_t uniqueNamesCount() const { return tree_.nodeCount(); }
    size_t totalRotations() const { return tree_.totalRotations(); }
    bool isBalanced() const { return tree_.isBalanced(); }

    JsonValue toVisualizationJson() const;

private:
    AVLTree tree_;
};

} // namespace smartindex

#endif // SMARTINDEX_SMARTSEARCH_H
