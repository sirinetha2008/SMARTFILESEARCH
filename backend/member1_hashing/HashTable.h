/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member1_hashing/HashTable.h
 * Team Member: Member 1 — Hashing and Exact Search
 * Module:      Custom Hash Table with Separate Chaining
 * Algorithms:  Polynomial rolling hash (FNV-1a variant), separate chaining
 *              collision resolution with singly linked bucket lists,
 *              insertion, lookup, update, deletion, and visualization export.
 * Complexity:  Average O(1) insert/search/delete; Worst-case O(n) on collisions.
 * ============================================================================
 */

#ifndef SMARTINDEX_HASHTABLE_H
#define SMARTINDEX_HASHTABLE_H

#include "../common/JsonUtil.h"
#include <cstddef>
#include <string>
#include <vector>

namespace smartindex {

/**
 * Singly linked list node inside a hash table bucket (separate chaining).
 */
struct HashNode {
    std::string key;
    std::string value; // Stores the unique record ID (e.g., "CON-1001")
    HashNode* next;

    HashNode(const std::string& k, const std::string& v)
        : key(k), value(v), next(nullptr) {}
};

struct HashStats {
    size_t bucketCount = 0;
    size_t entryCount = 0;
    size_t usedBuckets = 0;
    size_t collisionCount = 0;
    size_t maxChainLength = 0;
    double loadFactor = 0.0;
};

/**
 * Custom Hash Table implemented manually without std::unordered_map or std::map.
 */
class HashTable {
public:
    explicit HashTable(size_t initialCapacity = 19);
    ~HashTable();

    // Prevent shallow copies that cause double-free errors.
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Move semantics for safe ownership transfer.
    HashTable(HashTable&& other) noexcept;
    HashTable& operator=(HashTable&& other) noexcept;

    /**
     * Inserts a new key->value mapping or updates existing key.
     * Returns true if a new node was inserted, false if updated.
     */
    bool insert(const std::string& key, const std::string& value);

    /**
     * Updates an existing key's value. Returns false if key was not found.
     */
    bool update(const std::string& key, const std::string& newValue);

    /**
     * Searches for exact key match. Sets outValue and returns true if found.
     */
    bool search(const std::string& key, std::string& outValue) const;

    /**
     * Returns true if the key exists in the table.
     */
    bool contains(const std::string& key) const;

    /**
     * Deletes the node matching key. Returns true if removed.
     */
    bool remove(const std::string& key);

    /**
     * Removes all nodes and resets size counter without freeing bucket array.
     */
    void clear();

    size_t size() const { return entryCount_; }
    size_t bucketCount() const { return capacity_; }
    bool empty() const { return entryCount_ == 0; }

    /**
     * Computes deterministic bucket index using FNV-1a 64-bit hash modulo capacity.
     */
    size_t hashFunction(const std::string& key) const;

    HashStats getStats() const;

    /**
     * Exports real bucket chains and collision diagnostics for frontend visualization.
     */
    JsonValue toVisualizationJson(const std::string& tableName) const;

    /**
     * Collects all key-value entries currently stored.
     */
    std::vector<std::pair<std::string, std::string>> entries() const;

private:
    HashNode** buckets_;
    size_t capacity_;
    size_t entryCount_;

    void rehash(size_t newCapacity);
    static size_t nextPrime(size_t n);
    static bool isPrime(size_t n);
};

} // namespace smartindex

#endif // SMARTINDEX_HASHTABLE_H
