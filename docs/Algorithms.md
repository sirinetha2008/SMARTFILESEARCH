# Algorithms Explained

## 1. Hashing with Separate Chaining (Member 1)
Uses the 64-bit FNV-1a hash function mapped modulo a prime bucket count (`19` initially, expanding to the next prime when load factor exceeds `0.85`). Collisions are resolved using singly linked lists per bucket (`HashNode* next`). Phone numbers are normalized to digits only and emails to lowercase trimmed strings before hashing so formatting variations (`+91 98765-43210` vs `919876543210`) collide identically and are caught as duplicates.

## 2. Self-Balancing AVL Tree & Prefix Search (Member 2)
Each node stores a normalized lowercase key, original display label, a `std::vector<std::string>` of record IDs (supporting multiple contacts with identical names), height, and left/right pointers. After every insertion or deletion, heights and balance factors (`height(left) - height(right)`) are recomputed and rebalanced using:
- **LL Rotation**: single right rotation.
- **RR Rotation**: single left rotation.
- **LR Rotation**: left rotation on left child, then right rotation on node.
- **RL Rotation**: right rotation on right child, then left rotation on node.

Prefix range search prunes subtrees outside the prefix lexicographic range, visiting only ancestor paths and matching keys.

## 3. Binary Search Tree Traversals & Validation (Member 3)
Maintains alphabetical key ordering without rotations to contrast directly with the AVL tree height. Supports:
- **Inorder (L → Root → R)**: ascending alphabetical output.
- **Reverse Inorder (R → Root → L)**: descending alphabetical output.
- **Preorder (Root → L → R)** and **Postorder (L → R → Root)**.
- **Strict Validation**: recursively asserts `minKey < node->key < maxKey` across the entire tree.

## 4. Doubly Linked List LRU & Binary Max-Heap (Member 4)
Accessing a record inserts it at the head of the doubly linked list (or detaches and relinks it to the head if already present). Deleting a record removes its node safely by updating `prev`/`next` pointers. Frequently accessed rankings build a custom binary Max-Heap and extract the top `k` records using `siftUp` / `siftDown`.

## 5. LIFO Undo Stack (Member 5)
Deleted contact/document snapshots are pushed onto a custom singly-linked stack (`UndoStack`). Calling `POST /api/undo` pops the most recent snapshot in O(1), checks duplicate constraints, re-indexes across all four DSA modules, and persists back to JSON.
