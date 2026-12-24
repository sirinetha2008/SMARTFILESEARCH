/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member1_hashing/ExactSearch.cpp
 * Team Member: Member 1 — Hashing and Exact Search
 * Module:      Multi-Index Exact Lookup & Duplicate Detection Implementation
 * Algorithms:  O(1) average-case ID, phone, and email lookup with consistent
 *              normalization to prevent duplicate contacts.
 * ============================================================================
 */

#include "ExactSearch.h"

namespace smartindex {

ExactSearch::ExactSearch(size_t initialCapacity)
    : idTable_(initialCapacity),
      phoneTable_(initialCapacity),
      emailTable_(initialCapacity) {}

void ExactSearch::indexContact(const Contact& contact) {
    if (!contact.id.empty()) {
        idTable_.insert(contact.id, contact.id);
    }
    std::string normPhone = normalizePhone(contact.phoneNumber);
    if (!normPhone.empty()) {
        phoneTable_.insert(normPhone, contact.id);
    }
    std::string normEmail = normalizeEmail(contact.email);
    if (!normEmail.empty()) {
        emailTable_.insert(normEmail, contact.id);
    }
}

void ExactSearch::removeContact(const Contact& contact) {
    if (!contact.id.empty()) {
        idTable_.remove(contact.id);
    }
    std::string normPhone = normalizePhone(contact.phoneNumber);
    if (!normPhone.empty()) {
        std::string existing;
        if (phoneTable_.search(normPhone, existing) && existing == contact.id) {
            phoneTable_.remove(normPhone);
        }
    }
    std::string normEmail = normalizeEmail(contact.email);
    if (!normEmail.empty()) {
        std::string existing;
        if (emailTable_.search(normEmail, existing) && existing == contact.id) {
            emailTable_.remove(normEmail);
        }
    }
}

void ExactSearch::updateContact(const Contact& oldContact, const Contact& newContact) {
    removeContact(oldContact);
    indexContact(newContact);
}

void ExactSearch::indexDocument(const DocumentRecord& doc) {
    if (!doc.id.empty()) {
        idTable_.insert(doc.id, doc.id);
    }
}

void ExactSearch::removeDocument(const DocumentRecord& doc) {
    if (!doc.id.empty()) {
        idTable_.remove(doc.id);
    }
}

bool ExactSearch::findById(const std::string& id, std::string& outRecordId) const {
    return idTable_.search(trim(id), outRecordId);
}

bool ExactSearch::findByPhone(const std::string& phone, std::string& outRecordId) const {
    std::string norm = normalizePhone(phone);
    if (norm.empty()) return false;
    return phoneTable_.search(norm, outRecordId);
}

bool ExactSearch::findByEmail(const std::string& email, std::string& outRecordId) const {
    std::string norm = normalizeEmail(email);
    if (norm.empty()) return false;
    return emailTable_.search(norm, outRecordId);
}

DuplicateCheckResult ExactSearch::checkDuplicate(const std::string& phone,
                                                 const std::string& email,
                                                 const std::string& excludeId) const {
    DuplicateCheckResult res;
    bool dupPhone = false;
    bool dupEmail = false;
    std::string phoneOwner;
    std::string emailOwner;

    std::string normPhone = normalizePhone(phone);
    if (!normPhone.empty() && phoneTable_.search(normPhone, phoneOwner)) {
        if (phoneOwner != excludeId) {
            dupPhone = true;
        }
    }

    std::string normEmail = normalizeEmail(email);
    if (!normEmail.empty() && emailTable_.search(normEmail, emailOwner)) {
        if (emailOwner != excludeId) {
            dupEmail = true;
        }
    }

    if (dupPhone && dupEmail) {
        res.isDuplicate = true;
        res.field = "both";
        res.existingId = phoneOwner;
        res.message = "Duplicate phone number (" + phoneOwner + ") and email address (" + emailOwner + ") detected.";
    } else if (dupPhone) {
        res.isDuplicate = true;
        res.field = "phone";
        res.existingId = phoneOwner;
        res.message = "Duplicate phone number already registered to contact " + phoneOwner + ".";
    } else if (dupEmail) {
        res.isDuplicate = true;
        res.field = "email";
        res.existingId = emailOwner;
        res.message = "Duplicate email address already registered to contact " + emailOwner + ".";
    }
    return res;
}

void ExactSearch::clear() {
    idTable_.clear();
    phoneTable_.clear();
    emailTable_.clear();
}

JsonValue ExactSearch::getSummaryStatsJson() const {
    HashStats idS = idTable_.getStats();
    HashStats phS = phoneTable_.getStats();
    HashStats emS = emailTable_.getStats();
    JsonValue obj = JsonValue::object();
    obj.set("totalIndexedIds", idS.entryCount);
    obj.set("totalIndexedPhones", phS.entryCount);
    obj.set("totalIndexedEmails", emS.entryCount);
    obj.set("totalCollisions", idS.collisionCount + phS.collisionCount + emS.collisionCount);
    obj.set("idLoadFactor", idS.loadFactor);
    obj.set("phoneLoadFactor", phS.loadFactor);
    obj.set("emailLoadFactor", emS.loadFactor);
    return obj;
}

JsonValue ExactSearch::toVisualizationJson() const {
    JsonValue root = JsonValue::object();
    root.set("algorithm", "Hash Table with Separate Chaining (FNV-1a)");
    root.set("complexity", "O(1) average, O(n) worst-case");
    JsonValue tables = JsonValue::array();
    tables.push(idTable_.toVisualizationJson("ID Index"));
    tables.push(phoneTable_.toVisualizationJson("Phone Index"));
    tables.push(emailTable_.toVisualizationJson("Email Index"));
    root.set("tables", tables);
    root.set("summary", getSummaryStatsJson());
    return root;
}

} // namespace smartindex
