/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member4_history/LinkedList.cpp
 * Team Member: Member 4 — Linked List, History and Storage
 * Module:      Custom Doubly Linked List Implementation
 * Algorithms:  Pointer-safe doubly linked list with O(1) head insert,
 *              move-to-front relinking, bounded LRU eviction, safe cleanup.
 * ============================================================================
 */

#include "LinkedList.h"

namespace smartindex {

DoublyLinkedList::DoublyLinkedList(size_t maxCapacity)
    : head_(nullptr), tail_(nullptr), size_(0), maxCapacity_(maxCapacity) {}

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

void DoublyLinkedList::detachNode(DLLNode* node) {
    if (!node) return;
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        head_ = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        tail_ = node->prev;
    }
    node->prev = nullptr;
    node->next = nullptr;
}

void DoublyLinkedList::insertHeadNode(DLLNode* node) {
    node->prev = nullptr;
    node->next = head_;
    if (head_) {
        head_->prev = node;
    } else {
        tail_ = node;
    }
    head_ = node;
}

void DoublyLinkedList::trimExcess() {
    while (maxCapacity_ > 0 && size_ > maxCapacity_ && tail_) {
        DLLNode* victim = tail_;
        detachNode(victim);
        delete victim;
        --size_;
    }
}

void DoublyLinkedList::pushFrontOrMove(const HistoryEntry& entry) {
    DLLNode* curr = head_;
    while (curr) {
        if (curr->data.recordId == entry.recordId) {
            curr->data = entry;
            if (curr != head_) {
                detachNode(curr);
                insertHeadNode(curr);
            }
            return;
        }
        curr = curr->next;
    }

    DLLNode* node = new DLLNode(entry);
    insertHeadNode(node);
    ++size_;
    trimExcess();
}

void DoublyLinkedList::pushBack(const HistoryEntry& entry) {
    if (contains(entry.recordId)) return;
    DLLNode* node = new DLLNode(entry);
    node->next = nullptr;
    node->prev = tail_;
    if (tail_) {
        tail_->next = node;
    } else {
        head_ = node;
    }
    tail_ = node;
    ++size_;
    trimExcess();
}

bool DoublyLinkedList::removeById(const std::string& recordId) {
    DLLNode* curr = head_;
    while (curr) {
        if (curr->data.recordId == recordId) {
            detachNode(curr);
            delete curr;
            --size_;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool DoublyLinkedList::contains(const std::string& recordId) const {
    const DLLNode* curr = head_;
    while (curr) {
        if (curr->data.recordId == recordId) return true;
        curr = curr->next;
    }
    return false;
}

void DoublyLinkedList::clear() {
    DLLNode* curr = head_;
    while (curr) {
        DLLNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

std::vector<HistoryEntry> DoublyLinkedList::toVector(size_t limit) const {
    std::vector<HistoryEntry> out;
    const DLLNode* curr = head_;
    size_t count = 0;
    while (curr && (limit == 0 || count < limit)) {
        out.push_back(curr->data);
        curr = curr->next;
        ++count;
    }
    return out;
}

JsonValue DoublyLinkedList::toVisualizationJson(const std::string& listName) const {
    JsonValue obj = JsonValue::object();
    obj.set("name", listName);
    obj.set("size", size_);
    obj.set("maxCapacity", maxCapacity_);
    obj.set("headId", head_ ? JsonValue(head_->data.recordId) : JsonValue(nullptr));
    obj.set("tailId", tail_ ? JsonValue(tail_->data.recordId) : JsonValue(nullptr));

    JsonValue nodes = JsonValue::array();
    const DLLNode* curr = head_;
    size_t pos = 0;
    while (curr) {
        JsonValue n = curr->data.toJson();
        n.set("position", pos);
        n.set("hasPrev", curr->prev != nullptr);
        n.set("hasNext", curr->next != nullptr);
        n.set("prevId", curr->prev ? JsonValue(curr->prev->data.recordId) : JsonValue(nullptr));
        n.set("nextId", curr->next ? JsonValue(curr->next->data.recordId) : JsonValue(nullptr));
        nodes.push(n);
        curr = curr->next;
        ++pos;
    }
    obj.set("nodes", nodes);
    return obj;
}

} // namespace smartindex
