# CLAUDE.md — Member2
# CT077-3-2-DSTR Lab Work #1 | Part A: Array-Based | Merge Sort

## This Member's Identity

- **Part:** A — Array-Based Implementation
- **Sort Algorithm:** Merge Sort → expected O(n log n), growth ratio ≈ 4.9× when n goes 500→2000
- **Search Algorithms:** Linear Search (by ID and by Name) + Binary Search (by ID, after sort only)
- **Files:** `Member2.cpp`, `Member2.hpp`, `README.md`, `Makefile`
- **Output:** `results_Member2.txt`

## What to Build

A dynamically allocated student record system using a **raw pointer array** with manual
resizing. No `std::vector`, no STL containers of any kind.

The key point distinguishing Member2 from Member1: **Merge Sort instead of Bubble Sort**.
This is the entire point of having two array members — the group report will directly compare
the O(n²) vs O(n log n) growth rates, which only works if both implementations are real
and independently measured.

### Struct / Class Design

Define a `StudentRecord` struct in `Member2.hpp` (different name from Member1's `Student`):
```
struct StudentRecord {
    char id[12];              // e.g. "TP154321"
    char name[100];
    char progCode[10];
    int  year;
    float gpa;
    char contact[15];         // e.g. "012-3456789"
};
```

Define a `DynArray` class (or equivalent, different name from Member1) that owns:
- `StudentRecord* data` — raw heap-allocated array
- `int size` — current number of records
- `int maxSize` — current allocated capacity
- Manual resize when size == maxSize (e.g. grow by 1.5× or double)

Use `char[]` arrays for string fields — do not use `std::string` as a stored type.

### Required Operations

| Operation      | Specification                                                          |
|----------------|------------------------------------------------------------------------|
| Add            | Append. Reject duplicate ID. Reject GPA < 0 or > 4. Resize if needed. |
| Delete         | Remove by ID. Shift elements left. Reject if not found.               |
| Search Linear  | By ID (scan all). By Name (scan all). Return index or -1.             |
| Search Binary  | By ID only. Only valid after sorting by ID — see Binary Search Note.  |
| Display        | Print all records in current order.                                    |
| Sort (Merge)   | Sort all records by GPA ascending using Merge Sort. Support descending. |

### Merge Sort Implementation Note

Merge Sort on a raw array requires a temporary buffer for merging. Allocate a temp
`StudentRecord*` buffer of the same size as the array during the sort — remember to
`delete[]` it after sorting. Do NOT use any STL for this buffer.

### Binary Search Note

Same constraint as Member1: Binary Search by StudentID requires the array sorted by
StudentID, not by GPA. After T5 (sort by GPA), the array is sorted by GPA — running
binary search by StudentID on this is incorrect.

**Resolution:** Run Binary Search in T6 on an array that has been sorted by StudentID
specifically for this purpose, OR document clearly in the output that this is a limitation
and the binary search is being run on an ID-sorted copy/pass. Either approach is acceptable,
but it must be made explicit in both code comments and results output. Do not silently
produce wrong results.

## CSV Loading

- Path: `../datasets/students_500.csv` etc. (relative from Member2 folder)
- Use `fstream` with `char[]` buffers — no `std::string`, no STL parsing
- Skip header row
- Skip malformed rows, log a warning to console, continue loading
- No crash on bad input

## Timing (T1–T8 sequence — see root CLAUDE.md for full spec)

```cpp
#include <chrono>
auto t0 = std::chrono::high_resolution_clock::now();
// ... operation ...
auto t1 = std::chrono::high_resolution_clock::now();
auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
```

- Unit: **microseconds**
- T3 Add: insert 10 NEW records (use IDs "TP888801"–"TP888810" — different from Member1's
  IDs "TP999901"–"TP999910" to keep implementations clearly independent)
- T4 Linear Search: read `data[0].id`, `data[size/2].id`, `data[size-1].id` from loaded array
- T7 Delete: delete the same 10 records added in T3, average the time
- Reload fresh from CSV at the start of each dataset size run

## Edge Cases to Test and Verify

Run these and confirm output before doing full timing runs:

1. Search `"TP000001"` → must print "not found", not crash
2. Add GPA = `4.00` → must succeed
3. Add GPA = `1.00` → must succeed
4. Add GPA = `4.01` → must be rejected with error message
5. Add GPA = `-0.01` → must be rejected with error message
6. Add duplicate ID → must be rejected with error message
7. Delete a record, then delete same ID again → second must fail gracefully
8. Search on empty array → must not crash
9. Add 1 record, delete it, Display → must show empty state message
10. Feed a CSV with a malformed row → skip it, print warning, continue

## Memory Estimate

Print to console and results file:
```
Memory per record: sizeof(StudentRecord) bytes
Total at n=500:   sizeof(StudentRecord) * 500
Total at n=2000:  sizeof(StudentRecord) * 2000
Total at n=8000:  sizeof(StudentRecord) * 8000
Total at n=30000: sizeof(StudentRecord) * 30000
```
Note that Merge Sort requires O(n) auxiliary space for the temp buffer — call this out
explicitly in the memory notes section of the results file.

## Results File Format

Write `results_Member2.txt` after all 4 dataset runs:

```
=== Member2: Array + Merge Sort — Performance Results ===
Measurement unit: microseconds (us)

Operation            | n=500    | n=2000   | n=8000   | n=30000  | Ratio(2000/500) | Notes
---------------------|----------|----------|----------|----------|-----------------|------
T1 Load              |          |          |          |          |                 |
T2 Display All       |          |          |          |          |                 |
T3 Add (avg/10)      |          |          |          |          |                 |
T4 Search-Linear(avg)|          |          |          |          |                 |
T5 Sort (Merge)      |          |          |          |          |                 |
T6 Search-Binary(avg)|          |          |          |          |                 |
T7 Delete (avg/10)   |          |          |          |          |                 |
T8 Count             | N/A      | N/A      | N/A      | N/A      | N/A             | Array: N/A

Memory Estimate:
  n=500:    ___ bytes (+ ___ bytes Merge Sort buffer)
  n=2000:   ___ bytes (+ ___ bytes Merge Sort buffer)
  n=8000:   ___ bytes (+ ___ bytes Merge Sort buffer)
  n=30000:  ___ bytes (+ ___ bytes Merge Sort buffer)

Growth Ratio Analysis (for student to derive Big-O):
  Sort (Merge)     : n=2000 time ÷ n=500 time = ___x  (O(n log n) expected ≈ 4.9x)
  Search - Linear  : n=2000 time ÷ n=500 time = ___x  (O(n) expected ≈ 4x)
  Search - Binary  : n=2000 time ÷ n=500 time = ___x  (O(log n) expected ≈ flat)
```

Do NOT fill in the Big-O column — leave blank for the student to derive.

## Compile Command

```
g++ -std=c++17 -Wall -Wextra Member2.cpp -o Member2
```

## Style Notes (to differentiate from other members)

- Class name: `DynArray` (Member1 uses `ArraySystem`)
- Field names: `data`, `size`, `maxSize` (Member1 uses `records`, `count`, `capacity`)
- Comment style: block comments `/* */` at function level, inline `//` sparingly
- Function names: `insert`, `remove`, `searchLinear`, `searchBinary`,
  `printAll`, `mergeSort`, `merge` (helper)
- Main menu (if interactive): letter options (a/d/s/p/o/q) instead of numbers

## What Not To Do

- Do not use `std::vector` even as a merge buffer
- Do not use `std::string` for struct fields
- Do not confuse GPA-sorted and ID-sorted arrays for binary search
- Do not skip the edge case verification before timing runs
- Do not copy code from Member1, Member3, or Member4
