## Runtime & Memory Analysis

| Operation | Line Cost | # Times Executes | Total Cost |
|----------|-----------|------------------|------------|
| Read file & tokenize lines | 1 | n | n |
| Create Course objects | 1 | n | n |
| Insert into Vector | 1 | n | n |
| Insert into Hash Table (Chaining) | 1 | n (avg) | n |
| Insert into BST | log n | n | n log n (avg) |
| Search Vector for a single course | 1 | n | n |
| Search Hash Table for a single course | 1 | 1 (avg) | 1 |
| Search BST for a single course | log n | 1 | log n (avg) |
| Print all courses (Vector sorted) | n log n | 1 | n log n |
| Print all courses (Hash Table → sort) | n log n | 1 | n log n |
| Print all courses using BST (in-order) | 1 | n | n |
| Memory usage (Vector) | 1 | n | n |
| Memory usage (Hash Table) | tableSize | 1 | n + tableSize |
| Memory usage (BST) | 1 | n | n |
