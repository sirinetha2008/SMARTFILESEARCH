# Member 3 — BST and Ordered Record Management

## Files
- `BST.h` / `BST.cpp` — Custom Binary Search Tree supporting insertion, 0/1/2-child successor-based deletion, identical-name ID lists, inorder (ascending & descending), preorder, postorder traversals, and strict min/max key invariant validation.
- `RecordOrdering.h` / `RecordOrdering.cpp` — Provides ordered record ID streams for alphabetical listings.
- `test_bst.cpp` — Tests empty tree behavior, traversals, duplicate-name preservation, root deletion, and BST validation.

## Complexity
- Inorder / Preorder / Postorder Traversal: **O(n)**.
- Search / Insert / Delete (unbalanced BST): **O(h)**, which is **O(n)** in the worst case on sorted input.
