# Viva Questions & Answers — SmartIndex (Group 10)

### 1. Why did you implement custom data structures instead of using `std::map` or `std::unordered_map`?
The core academic goal of ADSA is to understand internal mechanics: pointer management, memory safety, hashing, collision chaining, tree rotations, and heap ordering. Using manual structs and pointers guarantees complete control over FNV-1a bucket chains, AVL rotation logs, BST traversals, and live visualization exports.

### 2. How does your Hash Table handle collisions?
It uses **separate chaining**: each bucket stores the head pointer of a singly linked list (`HashNode*`). When two keys hash to the same index, the new node is inserted at the head of that bucket's chain. Once the load factor (`entries / buckets`) exceeds `0.85`, the table rehashes into the next prime capacity.

### 3. Why normalize phone numbers and emails before hashing?
Users enter phones as `+91 98765-43210` or `919876543210` and emails with mixed case. Keeping digits only for phones and lowercasing emails ensures duplicate detection catches identical contacts in O(1) average time.

### 4. What is the difference between the AVL Tree and BST in SmartIndex?
Both index normalized names. The **AVL Tree** tracks node heights and performs `LL`, `RR`, `LR`, and `RL` rotations whenever `|balanceFactor| > 1`, guaranteeing **O(log n)** height for fast name and prefix range searches. The **BST** omits rotations and handles alphabetical inorder traversals, allowing us to directly compare balanced vs unbalanced heights in the visualizer.

### 5. How do you store two different people with the same name?
Each AVL and BST node stores a `std::vector<std::string> ids` instead of a single record ID. For example, two contacts named `Aarav Mehta` share one node while keeping separate unique IDs (`CON-1001`, `CON-1007`), phone numbers, and emails.

### 6. How does AVL prefix searching achieve O(log n + k)?
The recursive helper skips the left subtree when `node->key < prefix` and skips the right subtree once `node->key` is greater than `prefix` and no longer shares the prefix string. Thus it avoids scanning unrelated branches of the tree.

### 7. Why use a Doubly Linked List for Recent Activity?
A doubly linked list maintains `prev` and `next` pointers so moving a node to the head or removing a deleted node requires only O(1) pointer relinking without shifting array elements.

### 8. How are Frequently Accessed records ranked?
Every record access increments its counter. `HistoryManager::getFrequentlyAccessed(k)` pushes all accessed entries into a custom binary **Max-Heap** and extracts the top `k` items using `siftDown` in O(k log n).

### 9. How do you prevent partial index corruption if validation fails?
`RecordManager` runs input validation and duplicate checks **before** modifying the record vector or any index. If validation returns `400` or duplicate detection returns `409`, no hash table, tree, or history node is touched.

### 10. How does data survive an application restart?
`FileStorage` saves `contacts.json`, `documents.json`, and `history.json` atomically by writing to a `.tmp` file and renaming it. On startup, `RecordManager` parses those files and calls `rebuildAllIndexes()` to reconstruct every in-memory data structure from scratch.
