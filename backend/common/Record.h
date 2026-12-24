/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/common/Record.h
 * Team:        Group 10, Aurora University (Shared Common Model)
 * Purpose:     Base record definitions, normalization helpers, timestamp
 *              generation, and shared enums used across all five modules.
 * Algorithms:  Case-insensitive string normalization, digit-only phone
 *              normalization, whitespace trimming, ISO-8601 UTC timestamping.
 * ============================================================================
 */

#ifndef SMARTINDEX_RECORD_H
#define SMARTINDEX_RECORD_H

#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

namespace smartindex {

enum class RecordType {
    Contact,
    Document
};

inline std::string recordTypeToString(RecordType type) {
    return type == RecordType::Contact ? "contact" : "document";
}

inline std::string trim(const std::string& input) {
    size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

inline std::string toLowerCopy(const std::string& input) {
    std::string out = input;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
}

/**
 * Normalizes names for case-insensitive AVL / BST indexing and prefix search:
 * trims surrounding whitespace, collapses consecutive spaces, and lowercases.
 */
inline std::string normalizeName(const std::string& raw) {
    std::string trimmed = trim(raw);
    std::string out;
    out.reserve(trimmed.size());
    bool prevSpace = false;
    for (unsigned char c : trimmed) {
        if (std::isspace(c)) {
            if (!prevSpace) {
                out.push_back(' ');
                prevSpace = true;
            }
        } else {
            out.push_back(static_cast<char>(std::tolower(c)));
            prevSpace = false;
        }
    }
    return out;
}

/**
 * Normalizes email addresses for duplicate detection and exact hashing.
 */
inline std::string normalizeEmail(const std::string& raw) {
    return toLowerCopy(trim(raw));
}

/**
 * Normalizes phone numbers consistently by keeping only digits.
 * Handles "+91 98765-43210", "(555) 123-4567", etc. identically.
 */
inline std::string normalizePhone(const std::string& raw) {
    std::string out;
    out.reserve(raw.size());
    for (unsigned char c : raw) {
        if (std::isdigit(c)) {
            out.push_back(static_cast<char>(c));
        }
    }
    return out;
}

inline std::string currentIsoTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm utc{};
#if defined(_WIN32)
    gmtime_s(&utc, &now);
#else
    gmtime_r(&now, &utc);
#endif
    std::ostringstream oss;
    oss << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ");
    return oss.str();
}

/**
 * Base metadata shared by both Contact and Document records.
 * All custom indexes store unique record IDs referencing records owned by RecordManager.
 */
struct RecordBase {
    std::string id;
    RecordType type = RecordType::Contact;
    std::string displayName;   // fullName for contacts, documentName for documents
    std::string category;
    std::string createdAt;
    std::string updatedAt;
    int accessCount = 0;
};

} // namespace smartindex

#endif // SMARTINDEX_RECORD_H
