# CLAUDE.md — Member1
# CT077-3-2-DSTR Lab Work #1 | Part A: Array-Based | Bubble Sort

## This Member's Identity

- **Part:** A — Array-Based Implementation
- **Sort Algorithm:** Bubble Sort → expected O(n²), growth ratio ≈ 16× when n goes 500→2000
- **Search Algorithms:** Linear Search (by ID and by Name) + Binary Search (by ID, after sort only)
- **Files:** `Member1.cpp`, `Member1.hpp`, `README.md`, `Makefile`
- **Output:** `results_Member1.txt`

## What to Build

A dynamically allocated student record system using a **raw pointer array** with manual
resizing. No `std::vector`, no STL containers of any kind.

### Struct / Class Design

Define a `Student` struct in `Member1.hpp`:
```
struct Student {
    char studentID[12];       // e.g. "TP154321"
    char fullName[100];
    char programmeCode[10];
    int  yearOfStudy;
    float cgpa;
    char contactNumber[15];   // e.g. "012-3456789"
};
```

Define an `ArraySystem` class (or equivalent) that owns:
- `Student* records` — raw heap-allocated array
- `int count` — current number of records
- `int capacity` — current allocated capacity
- Manual resize (e.g. double capacity) when count == capacity

Use `char[]` arrays for string fields — do not use `std::string` as a stored type.

### Required Operations

| Operation      | Specification                                                          |
|----------------|------------------------------------------------------------------------|
| Add            | Append a new record. Reject duplicate StudentID. Reject CGPA < 0 or > 4. Resize array if needed. |
| Delete         | Remove by StudentID. Shift remaining elements left. Reject if not found. |
| Search Linear  | Search by StudentID (scan from index 0). Search by Name (scan from index 0). Return index or -1. |
| Search Binary  | By StudentID only. Array MUST be sorted first — assert or print error if called on unsorted data. |
| Display        | Print all records in current order.                                    |
| Sort (Bubble)  | Sort all records by CGPA ascending using Bubble Sort. Also support descending. Time this carefully. |

### Binary Search Note

Binary Search is only valid after sorting. In the test sequence:
- T4 runs Linear Search on unsorted data
- T5 sorts the data
- T6 runs Binary Search on the now-sorted data
The sort for T5 is by CGPA, but Binary Search is by StudentID — after sorting by CGPA,
a binary search by StudentID is no longer valid on a CGPA-sorted array.
**Resolution:** Sort by StudentID first for binary search comparison, OR make a note in
the output that binary search is run on an array sorted by StudentID separately.
Flag this clearly in both code comments and results output. Do not silently run binary
search on a CGPA-sorted array and report wrong results.

## CSV Loading

- Path: `../datasets/students_500.csv` etc. (relative from Member1 folder)
- Parse manually using `fstream` and `char` buffers — no `std::string`, no `getline` into
  a `std::string` (use `fstream::getline` into a `char[]` buffer instead)
- Skip the header row
- Skip malformed rows (wrong number of fields, non-numeric CGPA, etc.), log a warning
- Do not crash on a bad row

## Timing (T1–T8 sequence — see root CLAUDE.md for full spec)

```cpp
#include <chrono>
auto start = std::chrono::high_resolution_clock::now();
// ... operation ...
auto end = std::chrono::high_resolution_clock::now();
auto us  = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
```

- Unit: **microseconds**
- T3 Add: insert 10 NEW records (use IDs like "TP999901"–"TP999910"), average the time
- T4 Linear Search: use actual first/middle/last StudentID from the loaded array (read
  `records[0].studentID`, `records[count/2].studentID`, `records[count-1].studentID`)
- T7 Delete: delete the same 10 records added in T3, average the time
- Reload fresh from CSV at the start of each dataset size run — do not carry state between sizes

## Edge Cases to Test and Verify

Run these and confirm output before doing full timing runs:

1. Search `"TP000001"` → must print "not found", not crash
2. Add CGPA = `4.00` → must succeed
3. Add CGPA = `1.00` → must succeed
4. Add CGPA = `4.01` → must be rejected with error message
5. Add CGPA = `-0.01` → must be rejected with error message
6. Add duplicate StudentID → must be rejected with error message
7. Delete a record, then delete same ID again → second must print "not found"
8. Search on empty array → must print "structure is empty" or similar, not crash
9. Add 1 record to empty array, delete it, Display → must print "no records" or similar
10. Feed a CSV with a malformed row → must skip it and continue, print a warning

## Memory Estimate

Print to console and results file:
```
Memory per record: sizeof(Student) bytes
Total memory at n=500:   sizeof(Student) * 500  bytes
Total memory at n=2000:  sizeof(Student) * 2000 bytes
Total memory at n=8000:  sizeof(Student) * 8000 bytes
Total memory at n=30000: sizeof(Student) * 30000 bytes
```
Also note: capacity may exceed count due to resizing — factor this in if you track it.

## Results File Format

Write `results_Member1.txt` after all 4 dataset runs. Format:

```
=== Member1: Array + Bubble Sort — Performance Results ===
Measurement unit: microseconds (us)

Operation            | n=500    | n=2000   | n=8000   | n=30000  | Ratio(2000/500) | Notes
---------------------|----------|----------|----------|----------|-----------------|------
T1 Load              |          |          |          |          |                 |
T2 Display All       |          |          |          |          |                 |
T3 Add (avg/10)      |          |          |          |          |                 |
T4 Search-Linear(avg)|          |          |          |          |                 |
T5 Sort (Bubble)     |          |          |          |          |                 |
T6 Search-Binary(avg)|          |          |          |          |                 |
T7 Delete (avg/10)   |          |          |          |          |                 |
T8 Count             | N/A      | N/A      | N/A      | N/A      | N/A             | Array: N/A

Memory Estimate:
  n=500:    ___ bytes
  n=2000:   ___ bytes
  n=8000:   ___ bytes
  n=30000:  ___ bytes

Growth Ratio Analysis (for student to derive Big-O):
  Sort (Bubble)    : n=2000 time ÷ n=500 time = ___x  (O(n²) expected ≈ 16x)
  Search - Linear  : n=2000 time ÷ n=500 time = ___x  (O(n) expected ≈ 4x)
  Search - Binary  : n=2000 time ÷ n=500 time = ___x  (O(log n) expected ≈ flat)
```

Do NOT fill in the Big-O column with a guess — leave it blank for the student to derive.

## Compile Command

```
g++ -std=c++17 -Wall -Wextra Member1.cpp -o Member1
```

## Style Notes (to differentiate from other members)

- Use `ArraySystem` as the class name (Member2 should use something different like `DynArray`)
- Use `count` and `capacity` as field names
- Comment style: inline `//` comments on most lines
- Function names: `addRecord`, `deleteRecord`, `linearSearch`, `binarySearch`,
  `displayAll`, `bubbleSort`
- Main menu (if interactive): numbered options 1–7

## What Not To Do

- Do not use `std::vector` even as a temporary buffer
- Do not use `std::string` for struct fields
- Do not run Binary Search on a CGPA-sorted array and call it valid
- Do not skip the edge case verification before timing runs
- Do not copy code from Member2, Member3, or Member4
