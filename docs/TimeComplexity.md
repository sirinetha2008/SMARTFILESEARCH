# Time Complexity Analysis

| Operation | Data Structure | Average Case | Worst Case | Space |
| :--- | :--- | :--- | :--- | :--- |
| Exact search by ID / phone / email | Hash Table (Separate Chaining) | **O(1)** | O(n) | O(n + m) |
| Duplicate phone/email detection | Hash Table (Separate Chaining) | **O(1)** | O(n) | O(n) |
| AVL insert / delete | AVL Tree | **O(log n)** | **O(log n)** | O(n) |
| AVL exact name search | AVL Tree | **O(log n + k)** | **O(log n + k)** | O(log n) |
| AVL prefix range search | AVL Tree (pruned traversal) | **O(log n + k)** | **O(log n + k)** | O(log n) |
| BST inorder traversal (alphabetical) | BST | **O(n)** | **O(n)** | O(h) |
| BST insert / search / delete | Unbalanced BST | O(log n) | **O(n)** | O(h) |
| Insert recent record at head | Doubly Linked List | **O(1)** | **O(1)** | O(1) |
| Remove deleted record from history | Doubly Linked List | O(n) | O(n) | O(1) |
| Top-K frequently accessed ranking | Custom Binary Max-Heap | **O(n + k log n)** | O(n + k log n) | O(n) |
| Undo delete push / pop | Custom Linked Stack | **O(1)** | **O(1)** | O(1) |

## Measured Time vs. Theoretical Complexity
Theoretical Big-O describes how runtime **scales** as the number of records `n` grows. Measured execution time (displayed in microseconds `µs` inside the **Smart Search** page and **Compare Indexed vs Linear** benchmark) reflects actual CPU clock duration on the current dataset, including cache locality and constant-factor overhead. On small datasets (e.g., ~20 records), linear scan and indexed lookup can appear close in microseconds; as `n` scales into thousands, O(1) and O(log n) indexes vastly outperform O(n) scans.
