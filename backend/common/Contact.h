/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/common/Contact.h
 * Team:        Group 10, Aurora University (Shared Common Model)
 * Purpose:     Contact record data structure with JSON serialization helpers.
 * Algorithms:  Plain data model with normalized lookup key getters.
 * ============================================================================
 */

#ifndef SMARTINDEX_CONTACT_H
#define SMARTINDEX_CONTACT_H

#include "Record.h"
#include "JsonUtil.h"

namespace smartindex {

struct Contact {
    std::string id;
    std::string fullName;
    std::string phoneNumber;
    std::string email;
    std::string organization;
    std::string address;
    std::string category;
    std::string createdAt;
    std::string updatedAt;
    int accessCount = 0;

    std::string normalizedName() const { return normalizeName(fullName); }
    std::string normalizedPhone() const { return normalizePhone(phoneNumber); }
    std::string normalizedEmail() const { return normalizeEmail(email); }

    JsonValue toJson() const {
        JsonValue obj = JsonValue::object();
        obj.set("id", id);
        obj.set("type", "contact");
        obj.set("fullName", fullName);
        obj.set("name", fullName);
        obj.set("phoneNumber", phoneNumber);
        obj.set("email", email);
        obj.set("organization", organization);
        obj.set("address", address);
        obj.set("category", category);
        obj.set("createdAt", createdAt);
        obj.set("updatedAt", updatedAt);
        obj.set("accessCount", accessCount);
        return obj;
    }

    static Contact fromJson(const JsonValue& obj) {
        Contact c;
        c.id = obj.getString("id");
        c.fullName = obj.getString("fullName", obj.getString("name"));
        c.phoneNumber = obj.getString("phoneNumber");
        c.email = obj.getString("email");
        c.organization = obj.getString("organization");
        c.address = obj.getString("address");
        c.category = obj.getString("category", "General");
        c.createdAt = obj.getString("createdAt");
        c.updatedAt = obj.getString("updatedAt");
        c.accessCount = static_cast<int>(obj.getNumber("accessCount", 0));
        return c;
    }
};

} // namespace smartindex

#endif // SMARTINDEX_CONTACT_H
