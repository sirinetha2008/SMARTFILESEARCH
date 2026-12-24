/**
 * ============================================================================
 * SmartIndex - Unit Tests (Member 1: Hashing & Exact Search)
 * File:        backend/member1_hashing/test_hashing.cpp
 * Team Member: Member 1 — Hashing and Exact Search
 * Tests:       Empty table, insert/update/delete, separate-chaining collisions,
 *              duplicate phone/email detection, missing search, ID normalization.
 * ============================================================================
 */

#include "ExactSearch.h"
#include "HashTable.h"
#include <cassert>
#include <iostream>

using namespace smartindex;

int main() {
    std::cout << "[Member 1] Running Hash Table & ExactSearch tests...\n";

    // 1. Empty table behavior
    HashTable ht(7);
    assert(ht.empty());
    std::string out;
    assert(!ht.search("MISSING", out));
    assert(!ht.remove("MISSING"));

    // 2. Insert, search, update, delete
    assert(ht.insert("CON-1001", "CON-1001"));
    assert(!ht.insert("CON-1001", "CON-1001-UPDATED")); // update returns false
    assert(ht.search("CON-1001", out) && out == "CON-1001-UPDATED");
    assert(ht.update("CON-1001", "CON-1001"));
    assert(ht.search("CON-1001", out) && out == "CON-1001");

    // 3. Force collisions with small bucket count (separate chaining)
    HashTable smallTable(7);
    for (int i = 0; i < 30; ++i) {
        smallTable.insert("KEY-" + std::to_string(i), "VAL-" + std::to_string(i));
    }
    assert(smallTable.size() == 30);
    for (int i = 0; i < 30; ++i) {
        assert(smallTable.search("KEY-" + std::to_string(i), out));
        assert(out == "VAL-" + std::to_string(i));
    }
    HashStats st = smallTable.getStats();
    assert(st.entryCount == 30);
    assert(st.loadFactor <= 0.90); // rehashed cleanly
    assert(smallTable.remove("KEY-10"));
    assert(!smallTable.contains("KEY-10"));

    // 4. Duplicate phone & email detection with normalization
    ExactSearch es(11);
    Contact c1{"CON-1001", "Aarav Mehta", "+91 98765-43210", "Aarav@Aurora.edu", "Aurora", "", "Faculty", "", "", 0};
    es.indexContact(c1);

    assert(es.findById("CON-1001", out) && out == "CON-1001");
    assert(es.findByPhone("919876543210", out) && out == "CON-1001");
    assert(es.findByEmail("aarav@aurora.edu", out) && out == "CON-1001");

    DuplicateCheckResult dupPhone = es.checkDuplicate("(+91) 98765 43210", "other@example.com");
    assert(dupPhone.isDuplicate && dupPhone.field == "phone");

    DuplicateCheckResult dupEmail = es.checkDuplicate("1112223334", "  aarav@aurora.edu ");
    assert(dupEmail.isDuplicate && dupEmail.field == "email");

    // Excluding self during update must not flag duplicate
    DuplicateCheckResult selfCheck = es.checkDuplicate("+91 98765 43210", "aarav@aurora.edu", "CON-1001");
    assert(!selfCheck.isDuplicate);

    // Update contact removes stale phone/email entries
    Contact c1Updated = c1;
    c1Updated.phoneNumber = "9000011111";
    c1Updated.email = "new.aarav@aurora.edu";
    es.updateContact(c1, c1Updated);
    assert(!es.findByPhone("+91 98765-43210", out));
    assert(es.findByPhone("9000011111", out) && out == "CON-1001");
    assert(!es.findByEmail("aarav@aurora.edu", out));
    assert(es.findByEmail("new.aarav@aurora.edu", out) && out == "CON-1001");

    std::cout << "[Member 1] All Hashing & ExactSearch tests PASSED.\n";
    return 0;
}
