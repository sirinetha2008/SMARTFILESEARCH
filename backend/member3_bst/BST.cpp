/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member3_bst/BST.cpp
 * Team Member: Member 3 — BST and Ordered Record Management
 * Module:      Custom Binary Search Tree Implementation
 * Algorithms:  Iterative/recursive BST insert, successor-based delete,
 *              inorder/preorder/postorder traversals, strict range validation.
 * ============================================================================
 */

#include "BST.h"
#include <algorithm>

namespace smartindex {

BST::BST() : root_(nullptr), nodeCount_(0), totalIds_(0) {}

BST::~BST() {
    clear();
}

void BST::insert(const std::string& key, const std::string& displayLabel, const std::string& recordId) {
    if (key.empty() || recordId.empty()) return;
    root_ = insertHelper(root_, key, displayLabel, recordId);
}

BSTNode* BST::insertHelper(BSTNode* node, const std::string& key, const std::string& displayLabel, const std::string& recordId) {
    if (!node) {
        ++nodeCount_;
        ++totalIds_;
        return new BSTNode(key, displayLabel, recordId);
    }

    if (key < node->key) {
        node->left = insertHelper(node->left, key, displayLabel, recordId);
    } else if (key > node->key) {
        node->right = insertHelper(node->right, key, displayLabel, recordId);
    } else {
        if (std::find(node->ids.begin(), node->ids.end(), recordId) == node->ids.end()) {
            node->ids.push_back(recordId);
            ++totalIds_;
        }
    }
    return node;
}

BSTNode* BST::minValueNode(BSTNode* node) const {
    BSTNode* curr = node;
    while (curr && curr->left) {
        curr = curr->left;
    }
    return curr;
}

bool BST::remove(const std::string& key, const std::string& recordId) {
    if (key.empty() || recordId.empty()) return false;
    bool removed = false;
    root_ = removeHelper(root_, key, recordId, removed);
    return removed;
}

BSTNode* BST::removeHelper(BSTNode* node, const std::string& key, const std::string& recordId, bool& removed) {
    if (!node) return nullptr;

    if (key < node->key) {
        node->left = removeHelper(node->left, key, recordId, removed);
    } else if (key > node->key) {
        node->right = removeHelper(node->right, key, recordId, removed);
    } else {
        auto it = std::find(node->ids.begin(), node->ids.end(), recordId);
        if (it == node->ids.end()) return node;
        node->ids.erase(it);
        --totalIds_;
        removed = true;

        if (!node->ids.empty()) return node;

        if (!node->left || !node->right) {
            BSTNode* child = node->left ? node->left : node->right;
            delete node;
            --nodeCount_;
            return child;
        } else {
            BSTNode* succ = minValueNode(node->right);
            node->key = succ->key;
            node->displayLabel = succ->displayLabel;
            node->ids = succ->ids;

            std::vector<std::string> succIds = succ->ids;
            size_t savedTotal = totalIds_;
            bool dummy = false;
            for (const auto& sid : succIds) {
                node->right = removeHelper(node->right, succ->key, sid, dummy);
            }
            totalIds_ = savedTotal;
        }
    }
    return node;
}

bool BST::contains(const std::string& key) const {
    const BSTNode* curr = root_;
    while (curr) {
        if (key < curr->key) curr = curr->left;
        else if (key > curr->key) curr = curr->right;
        else return true;
    }
    return false;
}

void BST::destroy(BSTNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void BST::clear() {
    destroy(root_);
    root_ = nullptr;
    nodeCount_ = 0;
    totalIds_ = 0;
}

void BST::inorderAscHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    inorderAscHelper(node->left, out);
    for (const auto& id : node->ids) out.push_back(id);
    inorderAscHelper(node->right, out);
}

void BST::inorderDescHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    inorderDescHelper(node->right, out);
    for (const auto& id : node->ids) out.push_back(id);
    inorderDescHelper(node->left, out);
}

void BST::preorderHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    for (const auto& id : node->ids) out.push_back(id);
    preorderHelper(node->left, out);
    preorderHelper(node->right, out);
}

void BST::postorderHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    postorderHelper(node->left, out);
    postorderHelper(node->right, out);
    for (const auto& id : node->ids) out.push_back(id);
}

std::vector<std::string> BST::inorderAscending() const {
    std::vector<std::string> out;
    inorderAscHelper(root_, out);
    return out;
}

std::vector<std::string> BST::inorderDescending() const {
    std::vector<std::string> out;
    inorderDescHelper(root_, out);
    return out;
}

std::vector<std::string> BST::preorderTraversal() const {
    std::vector<std::string> out;
    preorderHelper(root_, out);
    return out;
}

std::vector<std::string> BST::postorderTraversal() const {
    std::vector<std::string> out;
    postorderHelper(root_, out);
    return out;
}

void BST::inorderKeysHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    inorderKeysHelper(node->left, out);
    out.push_back(node->displayLabel);
    inorderKeysHelper(node->right, out);
}

void BST::preorderKeysHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    out.push_back(node->displayLabel);
    preorderKeysHelper(node->left, out);
    preorderKeysHelper(node->right, out);
}

void BST::postorderKeysHelper(const BSTNode* node, std::vector<std::string>& out) const {
    if (!node) return;
    postorderKeysHelper(node->left, out);
    postorderKeysHelper(node->right, out);
    out.push_back(node->displayLabel);
}

bool BST::validateHelper(const BSTNode* node, const std::string* minKey, const std::string* maxKey) const {
    if (!node) return true;
    if ((minKey && node->key <= *minKey) || (maxKey && node->key >= *maxKey)) return false;
    return validateHelper(node->left, minKey, &node->key) &&
           validateHelper(node->right, &node->key, maxKey);
}

bool BST::isValidBST() const {
    return validateHelper(root_, nullptr, nullptr);
}

int BST::heightHelper(const BSTNode* node) const {
    if (!node) return 0;
    return 1 + std::max(heightHelper(node->left), heightHelper(node->right));
}

int BST::height() const {
    return heightHelper(root_);
}

JsonValue BST::nodeToJson(const BSTNode* node) const {
    if (!node) return JsonValue(nullptr);
    JsonValue obj = JsonValue::object();
    obj.set("key", node->key);
    obj.set("label", node->displayLabel);
    obj.set("duplicateCount", node->ids.size());
    JsonValue idsArr = JsonValue::array();
    for (const auto& id : node->ids) idsArr.push(JsonValue(id));
    obj.set("ids", idsArr);
    obj.set("left", nodeToJson(node->left));
    obj.set("right", nodeToJson(node->right));
    return obj;
}

JsonValue BST::toVisualizationJson() const {
    JsonValue root = JsonValue::object();
    root.set("algorithm", "Binary Search Tree (Unbalanced)");
    root.set("complexity", "Inorder O(n), Insert/Search O(n) worst-case");
    root.set("height", height());
    root.set("nodeCount", nodeCount_);
    root.set("recordRefCount", totalIds_);
    root.set("isValidBST", isValidBST());

    std::vector<std::string> inK, preK, postK;
    inorderKeysHelper(root_, inK);
    preorderKeysHelper(root_, preK);
    postorderKeysHelper(root_, postK);

    auto toJsonArr = [](const std::vector<std::string>& vec) {
        JsonValue arr = JsonValue::array();
        for (const auto& s : vec) arr.push(JsonValue(s));
        return arr;
    };

    JsonValue traversals = JsonValue::object();
    traversals.set("inorder", toJsonArr(inK));
    traversals.set("preorder", toJsonArr(preK));
    traversals.set("postorder", toJsonArr(postK));
    root.set("traversals", traversals);
    root.set("root", nodeToJson(root_));
    return root;
}

} // namespace smartindex
