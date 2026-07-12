# Student Management System

A console-based Student Management System written in C++ to practice core
Data Structures & Algorithms concepts: arrays, linear/binary search, and
sorting algorithms.

## Features

- **CRUD operations** on student records (Add, Display, Update, Delete)
- **Linear Search** — find a student by roll number in an unsorted list
- **Binary Search** — find a student by roll number after sorting
- **Sorting algorithms**
  - Bubble Sort — by roll number
  - Selection Sort — by marks (descending)
  - Insertion Sort — by name (alphabetical)
- Data is stored in a plain array (`Student students[MAX_STUDENTS]`)
- Records persist between runs in `students.txt`

## Project Structure

```
student-management-system/
├── main.cpp             # Menu-driven entry point
├── student.h            # Student struct
├── student_manager.h    # StudentManager class declaration
├── student_manager.cpp  # CRUD, search, sort, file I/O logic
├── Makefile
└── README.md
```

## Build & Run

```bash
make
./sms
```

Or compile manually:

```bash
g++ -std=c++11 -o sms main.cpp student_manager.cpp
./sms
```

## Menu

```
1. Add Student
2. Display All Students
3. Update Student
4. Delete Student
5. Search Student (Linear Search)
6. Search Student (Binary Search)
7. Sort by Roll No (Bubble Sort - needed before Binary Search)
8. Sort by Marks (Selection Sort)
9. Sort by Name (Insertion Sort)
0. Exit
```

Note: Binary search requires the records to be sorted by roll number first
(option 7), since binary search only works on sorted data.

## DSA Concepts Covered

| Concept        | Where |
|----------------|-------|
| Arrays         | Fixed-size array storage for student records |
| Linear Search  | `linearSearch()` — O(n) |
| Binary Search  | `binarySearch()` — O(log n), requires sorted array |
| Bubble Sort    | `bubbleSortByRollNo()` — O(n^2) |
| Selection Sort | `selectionSortByMarks()` — O(n^2) |
| Insertion Sort | `insertionSortByName()` — O(n^2) |
