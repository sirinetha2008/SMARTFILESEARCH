/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member4_history/HistoryManager.cpp
 * Team Member: Member 4 — Linked List, History and Storage
 * Module:      History Tracking & Frequently Accessed Max-Heap Implementation
 * Algorithms:  LRU doubly linked list updates, custom binary Max-Heap sift-up
 *              and sift-down extraction for O(k log n) top-K frequent records.
 * ============================================================================
 */

#include "HistoryManager.h"
#include "../common/Record.h"
#include <utility>

namespace smartindex {

void AccessMaxHeap::push(const AccessCounterEntry& item) {
    heap_.push_back(item);
    siftUp(heap_.size() - 1);
}

AccessCounterEntry AccessMaxHeap::extractMax() {
    AccessCounterEntry top = heap_.front();
    if (heap_.size() == 1) {
        heap_.pop_back();
        return top;
    }
    heap_.front() = heap_.back();
    heap_.pop_back();
    siftDown(0);
    return top;
}

void AccessMaxHeap::siftUp(size_t idx) {
    while (idx > 0) {
        size_t parent = (idx - 1) / 2;
        if (heap_[idx].count > heap_[parent].count ||
            (heap_[idx].count == heap_[parent].count && heap_[idx].lastAccessed > heap_[parent].lastAccessed)) {
            std::swap(heap_[idx], heap_[parent]);
            idx = parent;
        } else {
            break;
        }
    }
}

void AccessMaxHeap::siftDown(size_t idx) {
    size_t n = heap_.size();
    while (true) {
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;
        size_t largest = idx;

        auto better = [&](size_t a, size_t b) {
            if (heap_[a].count != heap_[b].count) return heap_[a].count > heap_[b].count;
            return heap_[a].lastAccessed > heap_[b].lastAccessed;
        };

        if (left < n && better(left, largest)) largest = left;
        if (right < n && better(right, largest)) largest = right;
        if (largest != idx) {
            std::swap(heap_[idx], heap_[largest]);
            idx = largest;
        } else {
            break;
        }
    }
}

HistoryManager::HistoryManager()
    : recentlyAccessed_(25), recentlyAdded_(25) {}

int HistoryManager::findCounterIndex(const std::string& recordId) const {
    for (size_t i = 0; i < accessCounters_.size(); ++i) {
        if (accessCounters_[i].recordId == recordId) return static_cast<int>(i);
    }
    return -1;
}

void HistoryManager::recordAccess(const std::string& recordId,
                                  const std::string& recordType,
                                  const std::string& label,
                                  const std::string& timestamp) {
    std::string ts = timestamp.empty() ? currentIsoTimestamp() : timestamp;
    HistoryEntry entry{recordId, recordType, label, ts, "accessed"};
    recentlyAccessed_.pushFrontOrMove(entry);

    int idx = findCounterIndex(recordId);
    if (idx >= 0) {
        accessCounters_[idx].count += 1;
        accessCounters_[idx].label = label;
        accessCounters_[idx].recordType = recordType;
        accessCounters_[idx].lastAccessed = ts;
    } else {
        accessCounters_.push_back({recordId, recordType, label, 1, ts});
    }
}

void HistoryManager::recordAdded(const std::string& recordId,
                                 const std::string& recordType,
                                 const std::string& label,
                                 const std::string& timestamp) {
    std::string ts = timestamp.empty() ? currentIsoTimestamp() : timestamp;
    HistoryEntry entry{recordId, recordType, label, ts, "added"};
    recentlyAdded_.pushFrontOrMove(entry);

    if (findCounterIndex(recordId) < 0) {
        accessCounters_.push_back({recordId, recordType, label, 0, ts});
    }
}

void HistoryManager::updateRecordLabel(const std::string& recordId, const std::string& newLabel) {
    int idx = findCounterIndex(recordId);
    if (idx >= 0) {
        accessCounters_[idx].label = newLabel;
    }
    auto recent = recentlyAccessed_.toVector();
    recentlyAccessed_.clear();
    for (auto& e : recent) {
        if (e.recordId == recordId) e.label = newLabel;
        recentlyAccessed_.pushBack(e);
    }
    auto added = recentlyAdded_.toVector();
    recentlyAdded_.clear();
    for (auto& e : added) {
        if (e.recordId == recordId) e.label = newLabel;
        recentlyAdded_.pushBack(e);
    }
}

void HistoryManager::setAccessCount(const std::string& recordId,
                                    const std::string& recordType,
                                    const std::string& label,
                                    int count,
                                    const std::string& lastAccessed) {
    int idx = findCounterIndex(recordId);
    if (idx >= 0) {
        accessCounters_[idx].count = count;
        accessCounters_[idx].label = label;
        accessCounters_[idx].recordType = recordType;
        if (!lastAccessed.empty()) accessCounters_[idx].lastAccessed = lastAccessed;
    } else {
        accessCounters_.push_back({recordId, recordType, label, count, lastAccessed});
    }
}

int HistoryManager::getAccessCount(const std::string& recordId) const {
    int idx = findCounterIndex(recordId);
    return idx >= 0 ? accessCounters_[idx].count : 0;
}

void HistoryManager::removeRecord(const std::string& recordId) {
    recentlyAccessed_.removeById(recordId);
    recentlyAdded_.removeById(recordId);
    int idx = findCounterIndex(recordId);
    if (idx >= 0) {
        accessCounters_.erase(accessCounters_.begin() + idx);
    }
}

void HistoryManager::clearRecentAccess() {
    recentlyAccessed_.clear();
}

void HistoryManager::clearAll() {
    recentlyAccessed_.clear();
    recentlyAdded_.clear();
    accessCounters_.clear();
}

std::vector<HistoryEntry> HistoryManager::getRecentlyAccessed(size_t limit) const {
    return recentlyAccessed_.toVector(limit);
}

std::vector<HistoryEntry> HistoryManager::getRecentlyAdded(size_t limit) const {
    return recentlyAdded_.toVector(limit);
}

std::vector<AccessCounterEntry> HistoryManager::getFrequentlyAccessed(size_t limit) const {
    AccessMaxHeap maxHeap;
    for (const auto& entry : accessCounters_) {
        if (entry.count > 0) {
            maxHeap.push(entry);
        }
    }
    std::vector<AccessCounterEntry> ranked;
    while (!maxHeap.empty() && (limit == 0 || ranked.size() < limit)) {
        ranked.push_back(maxHeap.extractMax());
    }
    return ranked;
}

void HistoryManager::restoreFromJson(const JsonValue& json) {
    clearAll();
    if (!json.isObject()) return;

    if (json.has("recentlyAccessed") && json.get("recentlyAccessed").isArray()) {
        for (const auto& item : json.get("recentlyAccessed").arr) {
            if (item.isObject()) {
                recentlyAccessed_.pushBack(HistoryEntry::fromJson(item));
            }
        }
    }
    if (json.has("recentlyAdded") && json.get("recentlyAdded").isArray()) {
        for (const auto& item : json.get("recentlyAdded").arr) {
            if (item.isObject()) {
                recentlyAdded_.pushBack(HistoryEntry::fromJson(item));
            }
        }
    }
    if (json.has("accessCounters") && json.get("accessCounters").isArray()) {
        for (const auto& item : json.get("accessCounters").arr) {
            if (item.isObject()) {
                AccessCounterEntry c;
                c.recordId = item.getString("recordId");
                c.recordType = item.getString("recordType", "contact");
                c.label = item.getString("label");
                c.count = static_cast<int>(item.getNumber("accessCount", 0));
                c.lastAccessed = item.getString("lastAccessed");
                if (!c.recordId.empty()) accessCounters_.push_back(c);
            }
        }
    }
}

JsonValue HistoryManager::toPersistenceJson() const {
    JsonValue obj = JsonValue::object();
    JsonValue accessedArr = JsonValue::array();
    for (const auto& e : recentlyAccessed_.toVector()) accessedArr.push(e.toJson());
    JsonValue addedArr = JsonValue::array();
    for (const auto& e : recentlyAdded_.toVector()) addedArr.push(e.toJson());
    JsonValue countsArr = JsonValue::array();
    for (const auto& c : accessCounters_) countsArr.push(c.toJson());

    obj.set("recentlyAccessed", accessedArr);
    obj.set("recentlyAdded", addedArr);
    obj.set("accessCounters", countsArr);
    return obj;
}

JsonValue HistoryManager::toVisualizationJson() const {
    JsonValue obj = JsonValue::object();
    obj.set("algorithm", "Doubly Linked List (LRU) + Binary Max-Heap");
    obj.set("complexity", "Head Insert O(1), Remove O(n), Top-K Frequent O(k log n)");
    obj.set("recentlyAccessedList", recentlyAccessed_.toVisualizationJson("Recently Accessed History"));
    obj.set("recentlyAddedList", recentlyAdded_.toVisualizationJson("Recently Added Records"));

    JsonValue freqArr = JsonValue::array();
    for (const auto& f : getFrequentlyAccessed(10)) {
        freqArr.push(f.toJson());
    }
    obj.set("frequentHeapRanking", freqArr);
    return obj;
}

} // namespace smartindex
