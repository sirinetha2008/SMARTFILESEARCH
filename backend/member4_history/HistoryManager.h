/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member4_history/HistoryManager.h
 * Team Member: Member 4 — Linked List, History and Storage
 * Module:      History Tracking & Frequently Accessed Max-Heap Ranking
 * Algorithms:  Doubly linked lists for recently accessed & recently added
 *              records; custom binary Max-Heap for top-K frequent record
 *              ranking without relying on std::priority_queue or std::map.
 * ============================================================================
 */

#ifndef SMARTINDEX_HISTORYMANAGER_H
#define SMARTINDEX_HISTORYMANAGER_H

#include "LinkedList.h"
#include <string>
#include <vector>

namespace smartindex {

struct AccessCounterEntry {
    std::string recordId;
    std::string recordType;
    std::string label;
    int count = 0;
    std::string lastAccessed;

    JsonValue toJson() const {
        JsonValue obj = JsonValue::object();
        obj.set("recordId", recordId);
        obj.set("recordType", recordType);
        obj.set("label", label);
        obj.set("accessCount", count);
        obj.set("lastAccessed", lastAccessed);
        return obj;
    }
};

/**
 * Custom binary Max-Heap used to rank the most frequently accessed records.
 */
class AccessMaxHeap {
public:
    void push(const AccessCounterEntry& item);
    bool empty() const { return heap_.empty(); }
    AccessCounterEntry extractMax();

private:
    std::vector<AccessCounterEntry> heap_;

    void siftUp(size_t idx);
    void siftDown(size_t idx);
};

class HistoryManager {
public:
    HistoryManager();

    void recordAccess(const std::string& recordId,
                      const std::string& recordType,
                      const std::string& label,
                      const std::string& timestamp = "");

    void recordAdded(const std::string& recordId,
                     const std::string& recordType,
                     const std::string& label,
                     const std::string& timestamp = "");

    void updateRecordLabel(const std::string& recordId, const std::string& newLabel);

    void setAccessCount(const std::string& recordId,
                        const std::string& recordType,
                        const std::string& label,
                        int count,
                        const std::string& lastAccessed = "");

    int getAccessCount(const std::string& recordId) const;

    void removeRecord(const std::string& recordId);

    void clearRecentAccess();
    void clearAll();

    std::vector<HistoryEntry> getRecentlyAccessed(size_t limit = 15) const;
    std::vector<HistoryEntry> getRecentlyAdded(size_t limit = 15) const;
    std::vector<AccessCounterEntry> getFrequentlyAccessed(size_t limit = 10) const;

    void restoreFromJson(const JsonValue& json);
    JsonValue toPersistenceJson() const;
    JsonValue toVisualizationJson() const;

private:
    DoublyLinkedList recentlyAccessed_;
    DoublyLinkedList recentlyAdded_;
    std::vector<AccessCounterEntry> accessCounters_;

    int findCounterIndex(const std::string& recordId) const;
};

} // namespace smartindex

#endif // SMARTINDEX_HISTORYMANAGER_H
