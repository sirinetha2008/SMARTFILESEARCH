/**
 * ============================================================================
 * SmartIndex - Integration Tests (Member 5: Full System & Restart Persistence)
 * File:        backend/member5_integration/test_integration.cpp
 * Team Member: Member 5 — Backend Integration and User Interface
 * Tests:       End-to-end CRUD across all 4 DSA indexes, duplicate blocking,
 *              update propagation, delete + undo stack, persistence across
 *              manager restarts, alphabetical BST ordering, and smart search.
 * ============================================================================
 */

#include "RecordManager.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace smartindex;

int main() {
    std::cout << "[Member 5] Running full SmartIndex integration tests...\n";

    std::string tempDir = "/tmp/smartindex_integration_test";
    std::filesystem::remove_all(tempDir);

    std::string createdContactId;
    std::string createdDocId;

    {
        RecordManager mgr(tempDir, false);
        assert(mgr.contactCount() == 0 && mgr.documentCount() == 0);

        // Create contact
        JsonValue cBody = JsonValue::object();
        cBody.set("fullName", "Neha Kulkarni");
        cBody.set("phoneNumber", "+91 98765 11122");
        cBody.set("email", "neha.k@aurora.edu");
        cBody.set("organization", "Aurora University");
        cBody.set("category", "Student");
        ApiResult cRes = mgr.createContact(cBody);
        assert(cRes.statusCode == 201 && cRes.success);
        createdContactId = cRes.data.getString("id");

        // Block duplicate phone/email
        JsonValue dupBody = JsonValue::object();
        dupBody.set("fullName", "Another User");
        dupBody.set("phoneNumber", "919876511122");
        dupBody.set("email", "different@aurora.edu");
        ApiResult dupRes = mgr.createContact(dupBody);
        assert(dupRes.statusCode == 409 && !dupRes.success);

        // Create document
        JsonValue dBody = JsonValue::object();
        dBody.set("documentName", "Neural Notes");
        dBody.set("fileType", "PDF");
        dBody.set("fileSizeKb", 512.0);
        dBody.set("category", "Study");
        dBody.set("tags", JsonValue("AI,Notes"));
        ApiResult dRes = mgr.createDocument(dBody);
        assert(dRes.statusCode == 201 && dRes.success);
        createdDocId = dRes.data.getString("id");

        // Smart search by ID, phone, email, and prefix
        assert(mgr.smartSearch(createdContactId).data.getNumber("count") == 1);
        assert(mgr.smartSearch("+919876511122").data.getNumber("count") == 1);
        assert(mgr.smartSearch("NEHA.K@AURORA.EDU").data.getNumber("count") == 1);
        assert(mgr.prefixSearch("ne").data.getNumber("count") == 2); // Neha + Neural Notes
        assert(mgr.smartSearch("nonexistent-xyz-999").data.getNumber("count") == 0);

        // Update contact name and ensure old name is gone from AVL/BST
        JsonValue upd = JsonValue::object();
        upd.set("fullName", "Zara Kulkarni");
        assert(mgr.updateContact(createdContactId, upd).statusCode == 200);
        assert(mgr.prefixSearch("neh").data.getNumber("count") == 0);
        assert(mgr.prefixSearch("zar").data.getNumber("count") == 1);

        // Delete & Undo Stack restore
        assert(mgr.deleteContact(createdContactId).statusCode == 200);
        assert(mgr.contactCount() == 0);
        assert(mgr.undoLastDelete().statusCode == 200);
        assert(mgr.contactCount() == 1);

        // Access record to populate history & frequency
        assert(mgr.getRecordById(createdContactId, true).statusCode == 200);
        assert(mgr.getRecordById(createdContactId, true).statusCode == 200);
        assert(mgr.getFrequentHistory(5).data.get("records").arr[0].getString("recordId") == createdContactId);
    }

    // Restart simulation: construct a fresh RecordManager over the same folder
    {
        RecordManager restarted(tempDir, false);
        assert(restarted.contactCount() == 1);
        assert(restarted.documentCount() == 1);
        assert(restarted.smartSearch("zara").data.getNumber("count") == 1);
        assert(restarted.smartSearch(createdDocId).data.getNumber("count") == 1);
        assert(restarted.getDashboardStats().data.getBool("avlBalanced"));
        assert(restarted.getDashboardStats().data.getBool("bstValid"));
        assert(restarted.getRecentHistory(5).data.get("recentlyAccessed").arr[0].getString("recordId") == createdContactId);
    }

    std::filesystem::remove_all(tempDir);
    std::cout << "[Member 5] All Integration & Restart Persistence tests PASSED.\n";
    return 0;
}
