/**
 * ============================================================================
 * SmartIndex - Unit Tests (Member 2: AVL Tree & Smart Search)
 * File:        backend/member2_avl/test_avl.cpp
 * Team Member: Member 2 — AVL Tree and Smart Search
 * Tests:       Empty tree, LL/RR/LR/RL rotations, duplicate names,
 *              case-insensitive prefix search, missing lookup, deletion
 *              and AVL balance invariant verification.
 * ============================================================================
 */

#include "AVLTree.h"
#include "SmartSearch.h"
#include <cassert>
#include <iostream>

using namespace smartindex;

int main() {
    std::cout << "[Member 2] Running AVL Tree & SmartSearch tests...\n";

    // 1. Empty tree
    AVLTree empty;
    assert(empty.empty());
    assert(empty.isBalanced());
    assert(empty.searchExact("alice").empty());
    assert(empty.searchPrefix("a").empty());

    // 2. LL Rotation (descending insert: c, b, a)
    {
        AVLTree ll;
        ll.insert("c", "C", "1");
        ll.insert("b", "B", "2");
        ll.insert("a", "A", "3");
        assert(ll.isBalanced());
        assert(ll.height() == 2);
        assert(!ll.recentRotations().empty() && ll.recentRotations().back().type == "LL");
    }

    // 3. RR Rotation (ascending insert: a, b, c)
    {
        AVLTree rr;
        rr.insert("a", "A", "1");
        rr.insert("b", "B", "2");
        rr.insert("c", "C", "3");
        assert(rr.isBalanced());
        assert(rr.height() == 2);
        assert(!rr.recentRotations().empty() && rr.recentRotations().back().type == "RR");
    }

    // 4. LR Rotation (c, a, b)
    {
        AVLTree lr;
        lr.insert("c", "C", "1");
        lr.insert("a", "A", "2");
        lr.insert("b", "B", "3");
        assert(lr.isBalanced());
        assert(lr.height() == 2);
        assert(!lr.recentRotations().empty() && lr.recentRotations().back().type == "LR");
    }

    // 5. RL Rotation (a, c, b)
    {
        AVLTree rl;
        rl.insert("a", "A", "1");
        rl.insert("c", "C", "2");
        rl.insert("b", "B", "3");
        assert(rl.isBalanced());
        assert(rl.height() == 2);
        assert(!rl.recentRotations().empty() && rl.recentRotations().back().type == "RL");
    }

    // 6. Duplicate names, case-insensitive prefix search & deletion rebalancing
    SmartSearch ss;
    ss.indexContact({"CON-1", "Aarav Mehta", "111", "a1@x.com", "", "", "", "", "", 0});
    ss.indexContact({"CON-2", "aarav  mehta", "222", "a2@x.com", "", "", "", "", "", 0});
    ss.indexContact({"CON-3", "Ananya Rao", "333", "a3@x.com", "", "", "", "", "", 0});
    ss.indexContact({"CON-4", "Vikram Nair", "444", "v@x.com", "", "", "", "", "", 0});

    assert(ss.isBalanced());
    assert(ss.searchExactName("AARAV MEHTA").size() == 2);
    assert(ss.searchByPrefix("a").size() == 3);
    assert(ss.searchByPrefix("aa").size() == 2);
    assert(ss.searchByPrefix("zzz").empty());

    // Delete one duplicate leaves the other intact
    ss.removeContact({"CON-1", "Aarav Mehta", "", "", "", "", "", "", "", 0});
    assert(ss.searchExactName("aarav mehta").size() == 1);
    assert(ss.searchExactName("aarav mehta")[0] == "CON-2");
    assert(ss.isBalanced());

    // Delete remaining records & verify balance holds throughout
    ss.removeContact({"CON-2", "Aarav Mehta", "", "", "", "", "", "", "", 0});
    ss.removeContact({"CON-3", "Ananya Rao", "", "", "", "", "", "", "", 0});
    assert(ss.isBalanced());

    std::cout << "[Member 2] All AVL Tree & SmartSearch tests PASSED.\n";
    return 0;
}
