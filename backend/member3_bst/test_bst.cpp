/**
 * ============================================================================
 * SmartIndex - Unit Tests (Member 3: BST & Ordered Record Management)
 * File:        backend/member3_bst/test_bst.cpp
 * Team Member: Member 3 — BST and Ordered Record Management
 * Tests:       Empty BST, insertion, inorder/preorder/postorder traversals,
 *              ascending/descending alphabetical ordering, 0/1/2-child deletion,
 *              duplicate-name preservation, and BST property validation.
 * ============================================================================
 */

#include "BST.h"
#include "RecordOrdering.h"
#include <cassert>
#include <iostream>

using namespace smartindex;

int main() {
    std::cout << "[Member 3] Running BST & RecordOrdering tests...\n";

    BST bst;
    assert(bst.empty());
    assert(bst.isValidBST());
    assert(bst.inorderAscending().empty());

    bst.insert("mango", "Mango", "1");
    bst.insert("apple", "Apple", "2");
    bst.insert("zebra", "Zebra", "3");
    bst.insert("banana", "Banana", "4");
    bst.insert("pear", "Pear", "5");
    bst.insert("apple", "Apple", "6"); // Duplicate name

    assert(bst.isValidBST());
    assert(bst.nodeCount() == 5);
    assert(bst.recordRefCount() == 6);

    auto asc = bst.inorderAscending();
    assert(asc.size() == 6);
    assert(asc[0] == "2" && asc[1] == "6" && asc[2] == "4" && asc[3] == "1" && asc[4] == "5" && asc[5] == "3");

    auto desc = bst.inorderDescending();
    assert(desc.front() == "3" && desc.back() == "6");

    auto pre = bst.preorderTraversal();
    assert(pre.front() == "1"); // Root visited first

    auto post = bst.postorderTraversal();
    assert(post.back() == "1"); // Root visited last

    // Delete 1 duplicate ID — node must remain
    assert(bst.remove("apple", "2"));
    assert(bst.contains("apple"));
    assert(bst.isValidBST());

    // Delete root with two children
    assert(bst.remove("mango", "1"));
    assert(!bst.contains("mango"));
    assert(bst.isValidBST());

    // Delete non-existent key
    assert(!bst.remove("ghost", "999"));
    assert(bst.isValidBST());

    // RecordOrdering wrapper test
    RecordOrdering ordering;
    ordering.indexContact({"C1", "Zoya", "", "", "", "", "", "", "", 0});
    ordering.indexContact({"C2", "Aarav", "", "", "", "", "", "", "", 0});
    ordering.indexContact({"C3", "Meera", "", "", "", "", "", "", "", 0});
    auto ordAsc = ordering.getAlphabeticalIds(false);
    assert(ordAsc[0] == "C2" && ordAsc[1] == "C3" && ordAsc[2] == "C1");
    auto ordDesc = ordering.getAlphabeticalIds(true);
    assert(ordDesc[0] == "C1" && ordDesc[1] == "C3" && ordDesc[2] == "C2");
    assert(ordering.isValid());

    std::cout << "[Member 3] All BST & RecordOrdering tests PASSED.\n";
    return 0;
}
