/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member2_avl/SmartSearch.cpp
 * Team Member: Member 2 — AVL Tree and Smart Search
 * Module:      Case-Insensitive Name & Prefix Smart Search Implementation
 * Algorithms:  Normalizes display names and delegates indexing/range lookup
 *              to the custom self-balancing AVL Tree.
 * ============================================================================
 */

#include "SmartSearch.h"

namespace smartindex {

void SmartSearch::indexContact(const Contact& contact) {
    tree_.insert(normalizeName(contact.fullName), contact.fullName, contact.id);
}

void SmartSearch::removeContact(const Contact& contact) {
    tree_.remove(normalizeName(contact.fullName), contact.id);
}

void SmartSearch::updateContact(const Contact& oldContact, const Contact& newContact) {
    tree_.remove(normalizeName(oldContact.fullName), oldContact.id);
    tree_.insert(normalizeName(newContact.fullName), newContact.fullName, newContact.id);
}

void SmartSearch::indexDocument(const DocumentRecord& doc) {
    tree_.insert(normalizeName(doc.documentName), doc.documentName, doc.id);
}

void SmartSearch::removeDocument(const DocumentRecord& doc) {
    tree_.remove(normalizeName(doc.documentName), doc.id);
}

void SmartSearch::updateDocument(const DocumentRecord& oldDoc, const DocumentRecord& newDoc) {
    tree_.remove(normalizeName(oldDoc.documentName), oldDoc.id);
    tree_.insert(normalizeName(newDoc.documentName), newDoc.documentName, newDoc.id);
}

std::vector<std::string> SmartSearch::searchExactName(const std::string& name) const {
    return tree_.searchExact(normalizeName(name));
}

std::vector<std::string> SmartSearch::searchByPrefix(const std::string& prefix) const {
    return tree_.searchPrefix(normalizeName(prefix));
}

void SmartSearch::clear() {
    tree_.clear();
}

JsonValue SmartSearch::toVisualizationJson() const {
    return tree_.toVisualizationJson();
}

} // namespace smartindex
