# Library Management System (C++)

A console library system built on two data structures I wrote from scratch: a singly linked list and a binary search tree.

## What it does

```
1. Add book
2. Display books (Linked List)
3. Display books (BST Inorder)
4. Search book (BST)
0. Exit
```

- **Add book:** stores the book's ID, title and author in both the list and the tree. Duplicate IDs are rejected.
- **Display (linked list):** shows books in the order they were added.
- **Display (BST):** an in-order traversal shows books sorted by ID.
- **Search (BST):** finds a book by ID. On a balanced tree this takes O(log n) steps, compared with O(n) for the list.
- Bad input (letters where a number is expected) is caught and asked again.
- All nodes are freed on exit, so nothing leaks.

## Run it

```bash
g++ -std=c++17 -o library main.cpp
./library
```

## Built with

C++ (standard library only): pointers, structs, recursion, dynamic memory
