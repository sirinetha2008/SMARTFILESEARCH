/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member2_avl/AVLTree.h
 * Team Member: Member 2 — AVL Tree and Smart Search
 * Module:      Self-Balancing AVL Tree
 * Algorithms:  Height tracking, balance factor calculation, LL / RR / LR / RL
 *              rotations, duplicate-name ID lists per node, exact name lookup,
 *              pruned prefix-based range searching.
 * Complexity:  Insert/Delete O(log n); Exact/Prefix Search O(log n + k).
 * ============================================================================
 */

#ifndef SMARTINDEX_AVLTREE_H
#define SMARTINDEX_AVLTREE_H

#include "../common/JsonUtil.h"
#include <string>
#include <vector>

namespace smartindex {

struct AVLNode {
    std::string key;                 // Normalized lowercase name
    std::string displayLabel;        // Original casing for display
    std::vector<std::string> ids;    // Supports multiple records with identical names
    int height;
    AVLNode* left;
    AVLNode* right;

    AVLNode(const std::string& k, const std::string& label, const std::string& id)
        : key(k), displayLabel(label), ids{id}, height(1), left(nullptr), right(nullptr) {}
};

struct AVLRotationLog {
    std::string type;      // "LL", "RR", "LR", "RL"
    std::string nodeKey;
    std::string operation; // "insert" or "delete"
};

class AVLTree {
public:
    AVLTree();
    ~AVLTree();

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const std::string& key, const std::string& displayLabel, const std::string& recordId);
    bool remove(const std::string& key, const std::string& recordId);
    void clear();

    std::vector<std::string> searchExact(const std::string& key) const;
    std::vector<std::string> searchPrefix(const std::string& prefix) const;

    int height() const { return getHeight(root_); }
    size_t nodeCount() const { return nodeCount_; }
    size_t recordRefCount() const { return totalIds_; }
    bool empty() const { return root_ == nullptr; }

    /**
     * Validates both BST ordering and AVL balance factor invariant [-1, 1].
     */
    bool isBalanced() const;

    const std::vector<AVLRotationLog>& recentRotations() const { return rotationHistory_; }
    void resetRotationStats() { rotationCount_ = 0; rotationHistory_.clear(); }
    size_t totalRotations() const { return rotationCount_; }

    JsonValue toVisualizationJson() const;

private:
    AVLNode* root_;
    size_t nodeCount_;
    size_t totalIds_;
    size_t rotationCount_;
    std::vector<AVLRotationLog> rotationHistory_;
    std::string currentOp_;

    int getHeight(const AVLNode* node) const;
    int getBalance(const AVLNode* node) const;
    void updateHeight(AVLNode* node);

    void recordRotation(const std::string& type, const std::string& key);

    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* rebalance(AVLNode* node);

    AVLNode* insertHelper(AVLNode* node, const std::string& key, const std::string& displayLabel, const std::string& recordId);
    AVLNode* removeHelper(AVLNode* node, const std::string& key, const std::string& recordId, bool& removed);
    AVLNode* minValueNode(AVLNode* node) const;
    void searchPrefixHelper(const AVLNode* node, const std::string& prefix, std::vector<std::string>& out) const;
    void destroy(AVLNode* node);
    bool validateHelper(const AVLNode* node, const std::string* minKey, const std::string* maxKey, int& outHeight) const;
    JsonValue nodeToJson(const AVLNode* node) const;
};

} // namespace smartindex

#endif // SMARTINDEX_AVLTREE_H
