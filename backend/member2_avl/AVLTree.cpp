/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member2_avl/AVLTree.cpp
 * Team Member: Member 2 — AVL Tree and Smart Search
 * Module:      Self-Balancing AVL Tree Implementation
 * Algorithms:  LL, RR, LR, RL rotations, pruned range prefix search,
 *              duplicate-name reference lists, invariant validator.
 * ============================================================================
 */

#include "AVLTree.h"
#include <algorithm>
#include <cmath>

namespace smartindex {

AVLTree::AVLTree()
    : root_(nullptr), nodeCount_(0), totalIds_(0), rotationCount_(0) {}

AVLTree::~AVLTree() {
    clear();
}

int AVLTree::getHeight(const AVLNode* node) const {
    return node ? node->height : 0;
}

int AVLTree::getBalance(const AVLNode* node) const {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void AVLTree::updateHeight(AVLNode* node) {
    if (node) {
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    }
}

void AVLTree::recordRotation(const std::string& type, const std::string& key) {
    ++rotationCount_;
    if (rotationHistory_.size() >= 25) {
        rotationHistory_.erase(rotationHistory_.begin());
    }
    rotationHistory_.push_back({type, key, currentOp_});
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLNode* AVLTree::rebalance(AVLNode* node) {
    updateHeight(node);
    int balance = getBalance(node);

    // Left heavy
    if (balance > 1) {
        if (getBalance(node->left) >= 0) {
            recordRotation("LL", node->key);
            return rotateRight(node);
        } else {
            recordRotation("LR", node->key);
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
    }

    // Right heavy
    if (balance < -1) {
        if (getBalance(node->right) <= 0) {
            recordRotation("RR", node->key);
            return rotateLeft(node);
        } else {
            recordRotation("RL", node->key);
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
    }

    return node;
}

void AVLTree::insert(const std::string& key, const std::string& displayLabel, const std::string& recordId) {
    if (key.empty() || recordId.empty()) return;
    currentOp_ = "insert";
    root_ = insertHelper(root_, key, displayLabel, recordId);
}

AVLNode* AVLTree::insertHelper(AVLNode* node, const std::string& key, const std::string& displayLabel, const std::string& recordId) {
    if (node == nullptr) {
        ++nodeCount_;
        ++totalIds_;
        return new AVLNode(key, displayLabel, recordId);
    }

    if (key < node->key) {
        node->left = insertHelper(node->left, key, displayLabel, recordId);
    } else if (key > node->key) {
        node->right = insertHelper(node->right, key, displayLabel, recordId);
    } else {
        // Identical normalized name — avoid duplicate ID entries
        if (std::find(node->ids.begin(), node->ids.end(), recordId) == node->ids.end()) {
            node->ids.push_back(recordId);
            ++totalIds_;
        }
        return node;
    }

    return rebalance(node);
}

AVLNode* AVLTree::minValueNode(AVLNode* node) const {
    AVLNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

bool AVLTree::remove(const std::string& key, const std::string& recordId) {
    if (key.empty() || recordId.empty()) return false;
    currentOp_ = "delete";
    bool removed = false;
    root_ = removeHelper(root_, key, recordId, removed);
    return removed;
}

AVLNode* AVLTree::removeHelper(AVLNode* node, const std::string& key, const std::string& recordId, bool& removed) {
    if (node == nullptr) return nullptr;

    if (key < node->key) {
        node->left = removeHelper(node->left, key, recordId, removed);
    } else if (key > node->key) {
        node->right = removeHelper(node->right, key, recordId, removed);
    } else {
        auto it = std::find(node->ids.begin(), node->ids.end(), recordId);
        if (it == node->ids.end()) {
            return node;
        }
        node->ids.erase(it);
        --totalIds_;
        removed = true;

        // If other records share this identical name, keep the node
        if (!node->ids.empty()) {
            return node;
        }

        // Standard BST deletion for AVL node with 0, 1, or 2 children
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* child = node->left ? node->left : node->right;
            delete node;
            --nodeCount_;
            return child;
        } else {
            AVLNode* successor = minValueNode(node->right);
            node->key = successor->key;
            node->displayLabel = successor->displayLabel;
            node->ids = successor->ids;

            // Remove the successor node completely without double-decrementing totalIds_
            std::vector<std::string> succIds = successor->ids;
            size_t savedTotal = totalIds_;
            bool dummyRemoved = false;
            for (const auto& sid : succIds) {
                node->right = removeHelper(node->right, successor->key, sid, dummyRemoved);
            }
            totalIds_ = savedTotal;
        }
    }

    return rebalance(node);
}

void AVLTree::destroy(AVLNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void AVLTree::clear() {
    destroy(root_);
    root_ = nullptr;
    nodeCount_ = 0;
    totalIds_ = 0;
}

std::vector<std::string> AVLTree::searchExact(const std::string& key) const {
    const AVLNode* curr = root_;
    while (curr != nullptr) {
        if (key < curr->key) {
            curr = curr->left;
        } else if (key > curr->key) {
            curr = curr->right;
        } else {
            return curr->ids;
        }
    }
    return {};
}

void AVLTree::searchPrefixHelper(const AVLNode* node, const std::string& prefix, std::vector<std::string>& out) const {
    if (!node) return;

    // Only traverse left subtree if keys smaller than node->key could start with prefix
    if (node->key >= prefix) {
        searchPrefixHelper(node->left, prefix, out);
    }

    if (node->key.compare(0, prefix.size(), prefix) == 0) {
        for (const auto& id : node->ids) {
            out.push_back(id);
        }
    }

    // Only traverse right subtree if node->key is less than prefix or still shares prefix
    if (node->key < prefix || node->key.compare(0, prefix.size(), prefix) == 0) {
        searchPrefixHelper(node->right, prefix, out);
    }
}

std::vector<std::string> AVLTree::searchPrefix(const std::string& prefix) const {
    std::vector<std::string> out;
    if (prefix.empty()) return out;
    searchPrefixHelper(root_, prefix, out);
    return out;
}

bool AVLTree::validateHelper(const AVLNode* node, const std::string* minKey, const std::string* maxKey, int& outHeight) const {
    if (!node) {
        outHeight = 0;
        return true;
    }
    if ((minKey && node->key <= *minKey) || (maxKey && node->key >= *maxKey)) {
        return false;
    }
    int lh = 0;
    int rh = 0;
    if (!validateHelper(node->left, minKey, &node->key, lh)) return false;
    if (!validateHelper(node->right, &node->key, maxKey, rh)) return false;
    if (std::abs(lh - rh) > 1) return false;
    outHeight = 1 + std::max(lh, rh);
    return outHeight == node->height;
}

bool AVLTree::isBalanced() const {
    int h = 0;
    return validateHelper(root_, nullptr, nullptr, h);
}

JsonValue AVLTree::nodeToJson(const AVLNode* node) const {
    if (!node) return JsonValue(nullptr);
    JsonValue obj = JsonValue::object();
    obj.set("key", node->key);
    obj.set("label", node->displayLabel);
    obj.set("height", node->height);
    obj.set("balanceFactor", getBalance(node));
    obj.set("duplicateCount", node->ids.size());
    JsonValue idsArr = JsonValue::array();
    for (const auto& id : node->ids) {
        idsArr.push(JsonValue(id));
    }
    obj.set("ids", idsArr);
    obj.set("left", nodeToJson(node->left));
    obj.set("right", nodeToJson(node->right));
    return obj;
}

JsonValue AVLTree::toVisualizationJson() const {
    JsonValue root = JsonValue::object();
    root.set("algorithm", "Self-Balancing AVL Tree");
    root.set("complexity", "Insert/Delete O(log n), Prefix Search O(log n + k)");
    root.set("height", height());
    root.set("nodeCount", nodeCount_);
    root.set("recordRefCount", totalIds_);
    root.set("isBalanced", isBalanced());
    root.set("totalRotations", rotationCount_);

    JsonValue rotArr = JsonValue::array();
    for (auto it = rotationHistory_.rbegin(); it != rotationHistory_.rend(); ++it) {
        JsonValue r = JsonValue::object();
        r.set("type", it->type);
        r.set("nodeKey", it->nodeKey);
        r.set("operation", it->operation);
        rotArr.push(r);
    }
    root.set("recentRotations", rotArr);
    root.set("root", nodeToJson(root_));
    return root;
}

} // namespace smartindex
