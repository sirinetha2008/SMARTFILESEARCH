/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member3_bst/RecordOrdering.cpp
 * Team Member: Member 3 — BST and Ordered Record Management
 * Module:      Alphabetical Record Ordering Service Implementation
 * Algorithms:  BST-backed alphabetical ordering (ascending / descending).
 * ============================================================================
 */

#include "RecordOrdering.h"

namespace smartindex {

void RecordOrdering::indexContact(const Contact& contact) {
    bst_.insert(normalizeName(contact.fullName), contact.fullName, contact.id);
}

void RecordOrdering::removeContact(const Contact& contact) {
    bst_.remove(normalizeName(contact.fullName), contact.id);
}

void RecordOrdering::updateContact(const Contact& oldContact, const Contact& newContact) {
    bst_.remove(normalizeName(oldContact.fullName), oldContact.id);
    bst_.insert(normalizeName(newContact.fullName), newContact.fullName, newContact.id);
}

void RecordOrdering::indexDocument(const DocumentRecord& doc) {
    bst_.insert(normalizeName(doc.documentName), doc.documentName, doc.id);
}

void RecordOrdering::removeDocument(const DocumentRecord& doc) {
    bst_.remove(normalizeName(doc.documentName), doc.id);
}

void RecordOrdering::updateDocument(const DocumentRecord& oldDoc, const DocumentRecord& newDoc) {
    bst_.remove(normalizeName(oldDoc.documentName), oldDoc.id);
    bst_.insert(normalizeName(newDoc.documentName), newDoc.documentName, newDoc.id);
}

std::vector<std::string> RecordOrdering::getAlphabeticalIds(bool descending) const {
    return descending ? bst_.inorderDescending() : bst_.inorderAscending();
}

std::vector<std::string> RecordOrdering::getPreorderIds() const {
    return bst_.preorderTraversal();
}

std::vector<std::string> RecordOrdering::getPostorderIds() const {
    return bst_.postorderTraversal();
}

JsonValue RecordOrdering::toVisualizationJson() const {
    return bst_.toVisualizationJson();
}

} // namespace smartindex
