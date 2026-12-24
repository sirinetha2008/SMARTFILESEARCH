/**
 * ============================================================================
 * SmartIndex - Unit Tests (Member 4: Linked List, History & Storage)
 * File:        backend/member4_history/test_history.cpp
 * Team Member: Member 4 — Linked List, History and Storage
 * Tests:       Doubly linked list push-front, move-to-front on re-access,
 *              delete by ID, clear history, Max-Heap frequent ranking,
 *              and atomic JSON file persistence round-trip.
 * ============================================================================
 */

#include "FileStorage.h"
#include "HistoryManager.h"
#include "LinkedList.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace smartindex;

int main() {
    std::cout << "[Member 4] Running LinkedList, HistoryManager & FileStorage tests...\n";

    // 1. Doubly linked list ordering
    DoublyLinkedList dll(3);
    assert(dll.empty());
    dll.pushFrontOrMove({"ID-1", "contact", "Alpha", "t1", "accessed"});
    dll.pushFrontOrMove({"ID-2", "contact", "Beta", "t2", "accessed"});
    dll.pushFrontOrMove({"ID-3", "document", "Gamma", "t3", "accessed"});
    auto list = dll.toVector();
    assert(list.size() == 3);
    assert(list[0].recordId == "ID-3" && list[2].recordId == "ID-1");

    // Re-access ID-1 moves it to head
    dll.pushFrontOrMove({"ID-1", "contact", "Alpha", "t4", "accessed"});
    assert(dll.head()->data.recordId == "ID-1");
    assert(dll.tail()->data.recordId == "ID-2");

    // Remove head and verify links
    assert(dll.removeById("ID-1"));
    assert(dll.size() == 2 && dll.head()->data.recordId == "ID-3");
    assert(dll.head()->prev == nullptr);

    // 2. HistoryManager & Max-Heap ranking
    HistoryManager hm;
    hm.recordAccess("C1", "contact", "Alice");
    hm.recordAccess("C2", "contact", "Bob");
    hm.recordAccess("C2", "contact", "Bob");
    hm.recordAccess("C2", "contact", "Bob");
    hm.recordAccess("D1", "document", "Spec");
    hm.recordAccess("D1", "document", "Spec");

    auto freq = hm.getFrequentlyAccessed(5);
    assert(freq.size() == 3);
    assert(freq[0].recordId == "C2" && freq[0].count == 3);
    assert(freq[1].recordId == "D1" && freq[1].count == 2);
    assert(freq[2].recordId == "C1" && freq[2].count == 1);

    hm.removeRecord("C2");
    assert(!hm.getRecentlyAccessed().empty());
    assert(hm.getRecentlyAccessed()[0].recordId != "C2");
    assert(hm.getFrequentlyAccessed(5)[0].recordId == "D1");

    // 3. Persistence round-trip to isolated temp directory
    std::string tempDir = "/tmp/smartindex_test_storage";
    std::filesystem::remove_all(tempDir);
    {
        FileStorage store(tempDir);
        std::vector<Contact> contacts = {
            {"CON-1001", "Test User", "9876543210", "test@aurora.edu", "Aurora", "Campus", "Student", "2026-12-01T00:00:00Z", "2026-12-01T00:00:00Z", 4}
        };
        std::vector<DocumentRecord> docs = {
            {"DOC-2001", "Notes", "PDF", 250.5, "/vault/notes.pdf", "Study", {"ADSA"}, "2026-12-01T00:00:00Z", "2026-12-01T00:00:00Z", 2}
        };
        assert(store.saveContacts(contacts, 1002));
        assert(store.saveDocuments(docs, 2002));
        assert(store.saveHistory(hm));
    }
    {
        FileStorage store(tempDir);
        std::vector<Contact> loadedC;
        std::vector<DocumentRecord> loadedD;
        int nextC = 0, nextD = 0;
        HistoryManager loadedH;
        assert(store.loadContacts(loadedC, nextC) && loadedC.size() == 1 && nextC == 1002);
        assert(store.loadDocuments(loadedD, nextD) && loadedD.size() == 1 && nextD == 2002);
        assert(store.loadHistory(loadedH) && loadedH.getFrequentlyAccessed(5)[0].recordId == "D1");
    }
    std::filesystem::remove_all(tempDir);

    std::cout << "[Member 4] All LinkedList, HistoryManager & FileStorage tests PASSED.\n";
    return 0;
}
