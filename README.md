# Swift-Load Logistics: Cargo Management System

This repository contains the full C++ implementation of the **Swift-Load Logistics** system, created for the Unit 19 Data Structures & Algorithms assignment.

## Included Files

*   **`main.cpp`**: The complete C++ source code. This file implements:
    *   **Goods ADT**: Handles cargo records, ensuring data integrity (no negative weights, empty strings, etc.).
    *   **AVL Tree**: Maintains an ordered, balanced structure for fast O(log n) warehouse inventory retrieval.
    *   **Queue**: Simulates a FIFO truck loading bay.
    *   **Stack**: Simulates LIFO cargo loading behavior.
    *   **Sorting Algorithms**: Compares Bubble Sort and QuickSort.
    *   **Routing Algorithms**: Demonstrates Dijkstra's and A* pathfinding.
*   **`output.txt`**: The terminal output confirming that all test cases (T1 to T8) run correctly, including a comparative benchmark of searching 10,000 items in the AVL tree vs a linear search.

## How to Compile and Run

1.  Ensure you have a C++17 compatible compiler installed (like `g++`).
2.  Open your terminal and navigate to this repository's folder.
3.  Compile the program using the following command:
    ```bash
    g++ -std=c++17 main.cpp -o main
    ```
4.  Run the compiled executable:
    ```bash
    ./main
    ```

## Performance Highlights
The program includes an automated benchmark comparing an AVL Tree against Linear Search over 10,000 generated items. The results prove the theoretical Big-O analysis, with the AVL Tree dramatically outperforming Linear Search at scale.
