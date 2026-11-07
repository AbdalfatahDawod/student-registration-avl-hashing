# Student Registration Management System

A console-based student registration management system developed in C as part of a university Data Structures course.

The project implements AVL Trees, Hash Tables, and Linked Lists to manage student records and course registrations.

## Features

### AVL Tree Operations
- Load student registration records from a text file.
- Insert students and course registrations.
- Search for students by name or ID.
- Update student information.
- List students registered in a specific course.
- Delete course registrations.
- Automatically balance the tree using AVL rotations.
- Display student records using in-order traversal.

### Hash Table Operations
- Build a hash table from stored student records.
- Insert and search for student records.
- Delete records.
- Handle hash collisions using linear probing.
- Perform rehashing when needed.
- Display hash table contents and information.

### File Handling
- Read registration data from `reg.txt`.
- Read and write student data using `students_hash.data`.
- Save hash table records to `reg.txt`.

## Data Structures and Concepts

- AVL Trees
- Hash Tables
- Singly Linked Lists
- Dynamic Memory Allocation
- Pointers and Structures
- File Handling
- Tree Rotations
- Linear Probing and Rehashing

## Project Files

- `main.c` — Main source code.
- `reg.txt` — Student registration records.
- `students_hash.data` — Student data used by the hash table.

## How to Run

1. Install GCC or another compatible C compiler.
2. Keep the source and data files in the same directory.
3. Compile using:

   `gcc main.c -o student-registration -lm`

4. Run the executable (`student-registration.exe` on Windows or `./student-registration` on Linux).
5. Use the console menus to perform AVL Tree and Hash Table operations.

The program reads and writes data files relative to its working directory.

## Project Information

**Course:** Data Structures

**Language:** C

**Project Type:** University Course Project
