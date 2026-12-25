# Binary Search Tree

[![CI Pipeline](https://github.com/branislavbajic/Binary_Search_Tree/actions/workflows/ci.yaml/badge.svg)](https://github.com/branislavbajic/Binary_Search_Tree/actions/workflows/ci.yaml)

A binary search tree implementation in C++20, with a console application and unit tests.

## Features and API

Create a tree and then use these public methods:

| Method | Description |
| --- | --- |
| `insert(int value)` | Inserts a value. Duplicate values are rejected with `std::logic_error`. |
| `deleteElement(int value)` | Removes a value. Throws `std::logic_error` if the value is not in the tree. |
| `search(int key)` | Searches for a value; returns an iterator equal to `end()` if it is not found. |
| `findMin()` / `findMax()` | Return iterators to the smallest/largest values, or `end()` if the tree is empty. |
| `findPredecessor(int key)` / `findSuccessor(int key)` | Return an iterator to the previous/next value. Return `end()` when no such value exists; throw `std::logic_error` if `key` is not in the tree. |
| `getNumberOfElements()` | Returns the number of values in the tree. |
| `printLevelOrder()` | Prints the tree's values in level-order traversal. |
| `restoreFromFile(const std::string& filename)` | Restores a tree from a preorder file (see format below). |

`search`, `findMin`, `findMax`, `findPredecessor`, and `findSuccessor` return `BST::Iterator` values. Check an iterator against `tree.end()` before dereferencing it with `*iterator`.

Example:

```cpp
#include <string>
#include "bst.h"

int main() {
    BST tree;
    tree.insert(8);
    tree.insert(3);
    tree.insert(10);

    const auto result = tree.search(3);
    if (result != tree.end()) {
        // Use *result to access the value.
    }

    const auto smallest = tree.findMin();
    if (smallest != tree.end()) {
        // Use *smallest to access the minimum value.
    }
}
```

## Import file format

`restoreFromFile` reads a whitespace-separated preorder traversal. Use `#` to represent an empty child. For example:

```text
8 3 1 # # 6 4 # # 7 # # 10 # 14 13 # # #
```

## Build

Requirements: CMake 3.20 or newer and a C++20-compatible compiler. CMake downloads Catch2 during configuration, so an internet connection is needed the first time.

```bash
cmake -S . -B build
cmake --build build
```

## Run tests

```bash
ctest --test-dir build --output-on-failure
```