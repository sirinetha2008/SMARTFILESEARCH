/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member4_history/LinkedList.h
 * Team Member: Member 4 — Linked List, History and Storage
 * Module:      Custom Doubly Linked List (LRU-style History)
 * Algorithms:  O(1) insert at head, O(1) move-to-front given node pointer,
 *              remove by record ID, clear list, bidirectional visualization.
 * Complexity:  Head Insert O(1); Remove by ID O(n); Move-to-front O(n) lookup
 *              + O(1) relink.
 * ============================================================================
 */

#ifndef SMARTINDEX_LINKEDLIST_H
#define SMARTINDEX_LINKEDLIST_H

#include "../common/JsonUtil.h"
#include <string>
#include <vector>

namespace smartindex {

struct HistoryEntry {
    std::string recordId;
    std::string recordType;  // "contact" or "document"
    std::string label;
    std::string timestamp;
    std::string action;      // "accessed", "added", "updated"

    JsonValue toJson() const {
        JsonValue obj = JsonValue::object();
        obj.set("recordId", recordId);
        obj.set("recordType", recordType);
        obj.set("label", label);
        obj.set("timestamp", timestamp);
        obj.set("action", action);
        return obj;
    }

    static HistoryEntry fromJson(const JsonValue& obj) {
        HistoryEntry e;
        e.recordId = obj.getString("recordId");
        e.recordType = obj.getString("recordType", "contact");
        e.label = obj.getString("label");
        e.timestamp = obj.getString("timestamp");
        e.action = obj.getString("action", "accessed");
        return e;
    }
};

struct DLLNode {
    HistoryEntry data;
    DLLNode* prev;
    DLLNode* next;

    explicit DLLNode(const HistoryEntry& entry)
        : data(entry), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
public:
    explicit DoublyLinkedList(size_t maxCapacity = 30);
    ~DoublyLinkedList();

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    /**
     * Inserts a record at the head. If already present, updates entry and moves to head.
     */
    void pushFrontOrMove(const HistoryEntry& entry);

    /**
     * Appends at tail (used when restoring persisted order from disk).
     */
    void pushBack(const HistoryEntry& entry);

    /**
     * Removes node matching recordId. Returns true if removed.
     */
    bool removeById(const std::string& recordId);

    /**
     * Returns true if recordId exists in the list.
     */
    bool contains(const std::string& recordId) const;

    void clear();

    std::vector<HistoryEntry> toVector(size_t limit = 0) const;

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    size_t maxCapacity() const { return maxCapacity_; }

    const DLLNode* head() const { return head_; }
    const DLLNode* tail() const { return tail_; }

    JsonValue toVisualizationJson(const std::string& listName) const;

private:
    DLLNode* head_;
    DLLNode* tail_;
    size_t size_;
    size_t maxCapacity_;

    void detachNode(DLLNode* node);
    void insertHeadNode(DLLNode* node);
    void trimExcess();
};

} // namespace smartindex

#endif // SMARTINDEX_LINKEDLIST_H
