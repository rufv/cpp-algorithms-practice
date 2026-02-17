# cpp-algorithms-practice
A comprehensive collection of algorithmic solutions in C++17. Covers fundamental data structures, sorting algorithms, custom hashing schemes, and graph traversal (DFS/BFS).
---
# Algorithms & Data Structures (C++ Implementation)

This repository contains a collection of algorithmic solutions and data structure implementations. The projects focus on performance optimization, efficient use of the C++ Standard Template Library (STL), and advanced problem-solving techniques.

## Project Structure

### [Sorting & STL Optimization](./Sorting-and-STL)
Focuses on custom sorting logic and efficient frequency analysis.
* **Frequency Sort (`frequency_sort.cpp`):** Sorts elements by frequency (descending) and value (ascending) using `std::map` and custom lambda comparators.
* **Relative Sort (`relative_sort.cpp`):** Orders elements of one array based on the relative order defined by another, optimized with `std::set` for $O(1)$ lookups.

### [Hashing Strategies & Data Management](./Hashing-Strategies)
* **Custom Hashing (`custom_hashing.cpp`):** Implementation of multiple hashing schemes (Open Addressing and Probing). Features analysis of collision rates and "probe" counts during data insertion.

### [Graph Theory & Dynamic Programming](./Graph-Theory)
Advanced pathfinding and optimization problems.
* **Longest Increasing Walk (`longest_increasing_walk.cpp`):** Finds the maximum length of a strictly increasing path in an $n \times n$ matrix.
* **Key Technique:** Uses **Depth-First Search (DFS)** combined with **Memoization** to reduce time complexity from exponential to $O(n^2)$.



## Technical Stack
- **Language:** C++17
- **Key APIs:** STL (Containers, Algorithms, Iterators), File I/O (`fstream`).
- **Concepts:** Big O Notation, Recursion, Memory Safety, Data Validation.



---
*Educational project for the "Algorithms and Data Structures" course.*
