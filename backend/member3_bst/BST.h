/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member3_bst/BST.h
 * Team Member: Member 3 — BST and Ordered Record Management
 * Module:      Custom Binary Search Tree (Unbalanced)
 * Algorithms:  Manual BST insertion, deletion (0/1/2 children), inorder,
 *              preorder, postorder traversals, ascending/descending ordering,
 *              strict BST property validation, visualization export.
 * Complexity:  Inorder traversal O(n); Search/Insert/Delete O(h) [O(n) worst].
 * ============================================================================
 */

#ifndef SMARTINDEX_BST_H
#define SMARTINDEX_BST_H

#include "../common/JsonUtil.h"
#include <string>
#include <vector>

namespace smartindex {

struct BSTNode {
    std::string key;                // Normalized alphabetical name
    std::string displayLabel;       // Original casing
    std::vector<std::string> ids;   // Supports identical names safely
    BSTNode* left;
    BSTNode* right;

    BSTNode(const std::string& k, const std::string& label, const std::string& id)
        : key(k), displayLabel(label), ids{id}, left(nullptr), right(nullptr) {}
};

class BST {
public:
    BST();
    ~BST();

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(const std::string& key, const std::string& displayLabel, const std::string& recordId);
    bool remove(const std::string& key, const std::string& recordId);
    bool contains(const std::string& key) const;
    void clear();

    std::vector<std::string> inorderAscending() const;
    std::vector<std::string> inorderDescending() const;
    std::vector<std::string> preorderTraversal() const;
    std::vector<std::string> postorderTraversal() const;

    bool isValidBST() const;
    int height() const;
    size_t nodeCount() const { return nodeCount_; }
    size_t recordRefCount() const { return totalIds_; }
    bool empty() const { return root_ == nullptr; }

    JsonValue toVisualizationJson() const;

private:
    BSTNode* root_;
    size_t nodeCount_;
    size_t totalIds_;

    BSTNode* insertHelper(BSTNode* node, const std::string& key, const std::string& displayLabel, const std::string& recordId);
    BSTNode* removeHelper(BSTNode* node, const std::string& key, const std::string& recordId, bool& removed);
    BSTNode* minValueNode(BSTNode* node) const;

    void inorderAscHelper(const BSTNode* node, std::vector<std::string>& out) const;
    void inorderDescHelper(const BSTNode* node, std::vector<std::string>& out) const;
    void preorderHelper(const BSTNode* node, std::vector<std::string>& out) const;
    void postorderHelper(const BSTNode* node, std::vector<std::string>& out) const;

    void inorderKeysHelper(const BSTNode* node, std::vector<std::string>& out) const;
    void preorderKeysHelper(const BSTNode* node, std::vector<std::string>& out) const;
    void postorderKeysHelper(const BSTNode* node, std::vector<std::string>& out) const;

    bool validateHelper(const BSTNode* node, const std::string* minKey, const std::string* maxKey) const;
    int heightHelper(const BSTNode* node) const;
    void destroy(BSTNode* node);
    JsonValue nodeToJson(const BSTNode* node) const;
};

} // namespace smartindex

#endif // SMARTINDEX_BST_H
