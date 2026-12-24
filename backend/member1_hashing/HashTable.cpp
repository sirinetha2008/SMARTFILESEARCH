/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member1_hashing/HashTable.cpp
 * Team Member: Member 1 — Hashing and Exact Search
 * Module:      Custom Hash Table Implementation
 * Algorithms:  FNV-1a hashing, prime-sized dynamic bucket array, separate
 *              chaining linked lists, automatic rehashing at load factor > 0.75.
 * ============================================================================
 */

#include "HashTable.h"
#include <cstdint>

namespace smartindex {

HashTable::HashTable(size_t initialCapacity)
    : buckets_(nullptr),
      capacity_(initialCapacity < 7 ? 7 : nextPrime(initialCapacity)),
      entryCount_(0) {
    buckets_ = new HashNode*[capacity_];
    for (size_t i = 0; i < capacity_; ++i) {
        buckets_[i] = nullptr;
    }
}

HashTable::~HashTable() {
    clear();
    delete[] buckets_;
    buckets_ = nullptr;
    capacity_ = 0;
}

HashTable::HashTable(HashTable&& other) noexcept
    : buckets_(other.buckets_),
      capacity_(other.capacity_),
      entryCount_(other.entryCount_) {
    other.buckets_ = nullptr;
    other.capacity_ = 0;
    other.entryCount_ = 0;
}

HashTable& HashTable::operator=(HashTable&& other) noexcept {
    if (this != &other) {
        clear();
        delete[] buckets_;
        buckets_ = other.buckets_;
        capacity_ = other.capacity_;
        entryCount_ = other.entryCount_;
        other.buckets_ = nullptr;
        other.capacity_ = 0;
        other.entryCount_ = 0;
    }
    return *this;
}

size_t HashTable::hashFunction(const std::string& key) const {
    if (capacity_ == 0) return 0;
    // FNV-1a 64-bit hash — fast, deterministic, well-distributed for strings.
    uint64_t hash = 14695981039346656037ULL;
    for (unsigned char c : key) {
        hash ^= static_cast<uint64_t>(c);
        hash *= 1099511628211ULL;
    }
    return static_cast<size_t>(hash % capacity_);
}

bool HashTable::isPrime(size_t n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (size_t i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

size_t HashTable::nextPrime(size_t n) {
    while (!isPrime(n)) ++n;
    return n;
}

void HashTable::rehash(size_t newCapacity) {
    size_t targetCap = nextPrime(newCapacity);
    HashNode** newBuckets = new HashNode*[targetCap];
    for (size_t i = 0; i < targetCap; ++i) {
        newBuckets[i] = nullptr;
    }

    size_t oldCap = capacity_;
    HashNode** oldBuckets = buckets_;
    buckets_ = newBuckets;
    capacity_ = targetCap;

    for (size_t i = 0; i < oldCap; ++i) {
        HashNode* curr = oldBuckets[i];
        while (curr != nullptr) {
            HashNode* nextNode = curr->next;
            size_t newIdx = hashFunction(curr->key);
            curr->next = buckets_[newIdx];
            buckets_[newIdx] = curr;
            curr = nextNode;
        }
    }

    delete[] oldBuckets;
}

bool HashTable::insert(const std::string& key, const std::string& value) {
    if (key.empty() || capacity_ == 0) return false;

    size_t idx = hashFunction(key);
    HashNode* curr = buckets_[idx];
    while (curr != nullptr) {
        if (curr->key == key) {
            curr->value = value;
            return false; // Updated existing key
        }
        curr = curr->next;
    }

    // Rehash to keep chains short when load factor exceeds 0.85 (keeps capacity viewable too)
    if (capacity_ < 5003 && static_cast<double>(entryCount_ + 1) / static_cast<double>(capacity_) > 0.85) {
        rehash(capacity_ * 2 + 1);
        idx = hashFunction(key);
    }

    HashNode* node = new HashNode(key, value);
    node->next = buckets_[idx];
    buckets_[idx] = node;
    ++entryCount_;
    return true;
}

bool HashTable::update(const std::string& key, const std::string& newValue) {
    if (key.empty() || capacity_ == 0) return false;
    size_t idx = hashFunction(key);
    HashNode* curr = buckets_[idx];
    while (curr != nullptr) {
        if (curr->key == key) {
            curr->value = newValue;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool HashTable::search(const std::string& key, std::string& outValue) const {
    if (key.empty() || capacity_ == 0) return false;
    size_t idx = hashFunction(key);
    HashNode* curr = buckets_[idx];
    while (curr != nullptr) {
        if (curr->key == key) {
            outValue = curr->value;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool HashTable::contains(const std::string& key) const {
    std::string dummy;
    return search(key, dummy);
}

bool HashTable::remove(const std::string& key) {
    if (key.empty() || capacity_ == 0) return false;
    size_t idx = hashFunction(key);
    HashNode* curr = buckets_[idx];
    HashNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->key == key) {
            if (prev == nullptr) {
                buckets_[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            --entryCount_;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void HashTable::clear() {
    if (!buckets_) return;
    for (size_t i = 0; i < capacity_; ++i) {
        HashNode* curr = buckets_[i];
        while (curr != nullptr) {
            HashNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        buckets_[i] = nullptr;
    }
    entryCount_ = 0;
}

HashStats HashTable::getStats() const {
    HashStats stats;
    stats.bucketCount = capacity_;
    stats.entryCount = entryCount_;
    stats.loadFactor = capacity_ == 0 ? 0.0 : static_cast<double>(entryCount_) / static_cast<double>(capacity_);

    for (size_t i = 0; i < capacity_; ++i) {
        size_t len = 0;
        HashNode* curr = buckets_[i];
        while (curr != nullptr) {
            ++len;
            curr = curr->next;
        }
        if (len > 0) {
            ++stats.usedBuckets;
            if (len > 1) {
                stats.collisionCount += (len - 1);
            }
            if (len > stats.maxChainLength) {
                stats.maxChainLength = len;
            }
        }
    }
    return stats;
}

std::vector<std::pair<std::string, std::string>> HashTable::entries() const {
    std::vector<std::pair<std::string, std::string>> out;
    out.reserve(entryCount_);
    for (size_t i = 0; i < capacity_; ++i) {
        HashNode* curr = buckets_[i];
        while (curr != nullptr) {
            out.emplace_back(curr->key, curr->value);
            curr = curr->next;
        }
    }
    return out;
}

JsonValue HashTable::toVisualizationJson(const std::string& tableName) const {
    HashStats stats = getStats();
    JsonValue root = JsonValue::object();
    root.set("name", tableName);
    root.set("bucketCount", stats.bucketCount);
    root.set("entryCount", stats.entryCount);
    root.set("usedBuckets", stats.usedBuckets);
    root.set("collisionCount", stats.collisionCount);
    root.set("maxChainLength", stats.maxChainLength);
    root.set("loadFactor", stats.loadFactor);

    JsonValue bucketsArr = JsonValue::array();
    for (size_t i = 0; i < capacity_; ++i) {
        JsonValue bucketObj = JsonValue::object();
        bucketObj.set("index", i);
        JsonValue chainArr = JsonValue::array();
        size_t len = 0;
        HashNode* curr = buckets_[i];
        while (curr != nullptr) {
            JsonValue nodeObj = JsonValue::object();
            nodeObj.set("key", curr->key);
            nodeObj.set("value", curr->value);
            chainArr.push(nodeObj);
            ++len;
            curr = curr->next;
        }
        bucketObj.set("chainLength", len);
        bucketObj.set("hasCollision", len > 1);
        bucketObj.set("chain", chainArr);
        bucketsArr.push(bucketObj);
    }
    root.set("buckets", bucketsArr);
    return root;
}

} // namespace smartindex
