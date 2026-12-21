# IBCC Document Attestation & Equivalence Application Tracking System

## Project Overview

This project implements an IBCC-style Document Attestation and Equivalence Application Tracking System using C++ and three different data structures.

The purpose of this project is to compare the performance of three data structures when managing a large number of student application records.

The system supports application insertion, searching, status updating, deletion, and performance benchmarking.

## Data Structures Implemented

### DS1 — Baseline: Unsorted Dynamic Array
- Stores application records sequentially.
- Searches records using linear search.
- Inserts applications at the end.
- Supports updating and deleting applications.
- Search complexity: O(N).

### DS2 — Intermediate: AVL Tree
- Stores applications according to Application ID.
- Maintains a balanced binary search tree.
- Supports insertion, searching, updating, and deletion.
- Search complexity: O(log N).

### DS3 — Optimized: Hash Table (Open Addressing)
- Uses Application ID as the key.
- Calculates indexes using a hash function.
- Handles collisions using linear probing.
- Supports insertion, searching, updating, and deletion.
- Average search complexity: O(1).
- Worst-case search complexity: O(N).

## Dataset

The system uses synthetic student application records.

Each application contains:
- Application ID
- Student Name
- Document Type
- Application Status

The project supports benchmarking with:
- 10,000 records
- 25,000 records
- 50,000 records
- 100,000 records

## Performance Evaluation

The three data structures are evaluated based on:
- Insertion time
- Search time
- Status update time
- Deletion time
- Estimated memory usage

## Technologies Used

- C++
- Visual Studio Code
- Git and GitHub
- C++ Standard Library

## Project Structure

```text
IBCC-Application-Tracking-System/
│
├── Data_Structure_1_Unsorted_Array/
│   └── ibcc_unsorted_dynamic_array.cpp
│
├── Data_Structure_2_AVL_Tree/
│   └── ibcc_avl_tree.cpp
│
├── Data_Structure_3_Hash_Table/
│   └── ibcc_hash_table.cpp
│
├── README.md
└── .gitignore
```

## How to Compile and Run

Compile each program using a C++17 compiler.

### DS1 — Unsorted Dynamic Array

```bash
g++ -std=c++17 -O2 ibcc_unsorted_dynamic_array.cpp -o array.exe
```

### DS2 — AVL Tree

```bash
g++ -std=c++17 -O2 ibcc_avl_tree.cpp -o avl.exe
```

### DS3 — Hash Table

```bash
g++ -std=c++17 -O2 ibcc_hash_table.cpp -o hash.exe
```

## Project Objective

The main objective is to understand how different data structures affect the efficiency of application management operations and to identify which structure provides better performance for different workloads.

---

**Project Title:** IBCC Document Attestation & Equivalence Application Tracking System

**Language:** C++
