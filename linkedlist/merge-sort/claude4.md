# CLAUDE.md — Member4
# CT077-3-2-DSTR Lab Work #1 | Part B: Linked List | Selection Sort

## This Member's Identity

- **Part:** B — Linked List-Based Implementation
- **Sort Algorithm:** Selection Sort → expected O(n²), growth ratio ≈ 16× when n goes 500→2000
- **Search Algorithm:** Linear Search only (by ID and by Name) — Binary Search is N/A
- **Extra Operations:** Insert at beginning / end / position, Count
- **Files:** `Member4.cpp`, `Member4.hpp`, `README.md`, `Makefile`
- **Output:** `results_Member4.txt`

## What to Build

A singly linked list student record system built entirely from scratch with raw Node pointers.
No `std::list`, no STL containers of any kind.

Member4 and Member3 both implement linked lists — they MUST use different sort algorithms
(Selection Sort vs Quick Sort) and must look like independently authored code. Vary naming,
structure, and style so they are clearly distinct.

### Node and List Design

Define in `Member4.hpp` (different naming from Member3):

```cpp
struct SRecord {            // different name from Member3's "Info"
    char sID[12];           // different field names from Member3
    char sName[100];
    char sProg[10];
    int  sYear;
    float sCGPA;
    char sPhone[15];
};

struct ListNode {           // different name from Member3's "Node"
    SRecord record;
    ListNode* link;         // "link" instead of "next"
};

class StudentList {         // different name from Member3's "LinkedList"
private:
    ListNode* front;        // "front" instead of "head"
    int       total;        // "total" instead of "nodeCount"
public:
    StudentList();
    ~StudentList();         // free all nodes — no memory leaks
    // ... operations ...
};
```

Use `char[]` for all string fields — no `std::string` as stored types.

### Required Operations

| Operation          | Specification                                                       |
|--------------------|---------------------------------------------------------------------|
| Insert at Begin    | New node, link = front, front = new node. O(1).                    |
| Insert at End      | Traverse to last node, attach new node. O(n).                      |
| Insert at Position | Insert before node at 0-indexed position `pos`. O(n). Handle out-of-range. |
| Delete             | Remove node by StudentID. Free the node. Handle not-found gracefully. |
| Search by ID       | Linear scan from front. Return pointer or nullptr.                  |
| Search by Name     | Linear scan from front. Return pointer or nullptr.                  |
| Display            | Traverse from front, print all records.                             |
| Count              | Return `total` (O(1) — maintained as running count, not re-traversed). |
| Sort by CGPA       | Selection Sort on the linked list. See Sort Note below.             |

### Sort Note (Ambiguous Requirement — Flag This)

Same ambiguity as Member3: Part B's required-operations list does not include Sort, but the
Algorithm Requirements section and the group comparison table imply all four members must sort.
Member4 implements Selection Sort on the linked list.

Add this comment at the top of the sort function:
```cpp
// NOTE: Sort is not explicitly required in Part B's operations list, but implemented here
// per the Algorithm Requirements and group report Cross-Member Comparison Table.
// Selection Sort implemented by swapping SRecord data between nodes (not relinking pointers).
```

### Selection Sort on Linked List

Selection Sort: for each position, scan the remaining nodes to find the minimum CGPA,
then swap data with the current position. Two nested traversals → O(n²) confirmed.
Use **data swap** (swap `SRecord` structs, not pointers) — simpler and correct.

This is deliberately the slower algorithm compared to Member3's Quick Sort. The O(n²)
growth rate at n=30,000 will be dramatically visible and is intentional for comparison.

## CSV Loading

- Path: `../datasets/students_500.csv` etc. (relative from Member4 folder)
- Use `fstream` with `char[]` buffers — no `std::string`, no STL parsing
- Insert each valid record at the END during loading for consistent ordering
- Skip malformed rows, print warning, continue loading
- No crash on bad input

## Timing (T1–T8 sequence — see root CLAUDE.md for full spec)

```cpp
#include <chrono>
using namespace std::chrono;
auto s = high_resolution_clock::now();
// ... operation ...
auto e = high_resolution_clock::now();
long long us = duration_cast<microseconds>(e - s).count();
```

- Unit: **microseconds**
- T3 Add: insert 10 NEW records at the END (IDs "TP666601"–"TP666610" — different from
  Member3's "TP777701"–"TP777710"), average the time
- T4 Linear Search: traverse to find the first/middle/last node's sID for test input
- T6 Search Binary: N/A — print "N/A (linked list has no random access)" in results
- T7 Delete: delete the same 10 records from T3, average the time
- T8 Count: call Count() and time it — should be O(1) (return total directly)
- Reload fresh from CSV at the start of each dataset run (delete all nodes, re-insert)

## Edge Cases to Test and Verify

Run these and confirm actual output before doing timing runs:

1. Search `"TP000001"` → must print "record not found", not crash
2. Insert sCGPA = `4.00` → must succeed
3. Insert sCGPA = `1.00` → must succeed
4. Insert sCGPA = `4.01` → must be rejected with error message
5. Insert sCGPA = `-0.01` → must be rejected with error message
6. Insert duplicate sID → must be rejected with error message
7. Delete a record, delete same sID again → second must fail gracefully
8. Search on empty list (front == nullptr) → must not crash
9. Insert 1 record, delete it, Display → show empty-list state message
10. Insert at position 0 on empty list → must succeed (becomes front)
11. Insert at position beyond list length → handle gracefully (append at end)
12. Feed a CSV with a malformed row → skip, print warning, continue

## Memory Estimate

```
Memory per node: sizeof(ListNode) bytes  [SRecord + link pointer]
Total at n=500:   sizeof(ListNode) * 500
Total at n=2000:  sizeof(ListNode) * 2000
Total at n=8000:  sizeof(ListNode) * 8000
Total at n=30000: sizeof(ListNode) * 30000
```
Note: no capacity overhead (unlike array), but each node carries a `link` pointer.
Note: Selection Sort does NOT require auxiliary memory — O(1) space for sort (only temp
SRecord swap variable). Call this out explicitly in the results memory notes.

## Results File Format

Write `results_Member4.txt` after all 4 dataset runs:

```
=== Member4: Linked List + Selection Sort — Performance Results ===
Measurement unit: microseconds (us)

Operation            | n=500    | n=2000   | n=8000   | n=30000  | Ratio(2000/500) | Notes
---------------------|----------|----------|----------|----------|-----------------|------
T1 Load              |          |          |          |          |                 | Inserts at end
T2 Display All       |          |          |          |          |                 |
T3 Insert(end,avg/10)|          |          |          |          |                 |
T4 Search-Linear(avg)|          |          |          |          |                 |
T5 Sort (Selection)  |          |          |          |          |                 |
T6 Search-Binary     | N/A      | N/A      | N/A      | N/A      | N/A             | No random access
T7 Delete (avg/10)   |          |          |          |          |                 |
T8 Count             |          |          |          |          |                 | O(1) - maintained

Memory Estimate:
  n=500:    ___ bytes (sizeof(ListNode) = ___ bytes, O(1) sort space)
  n=2000:   ___ bytes
  n=8000:   ___ bytes
  n=30000:  ___ bytes

Growth Ratio Analysis (for student to derive Big-O):
  Sort (Selection) : n=2000 time ÷ n=500 time = ___x  (O(n²) expected ≈ 16x)
  Search - Linear  : n=2000 time ÷ n=500 time = ___x  (O(n) expected ≈ 4x)
  Count            : n=2000 time ÷ n=500 time = ___x  (O(1) expected ≈ flat)
```

Do NOT fill in the Big-O column — leave blank for the student to derive.

## Compile Command

```
g++ -std=c++17 -Wall -Wextra Member4.cpp -o Member4
```

## Style Notes (to differentiate from other members, especially Member3)

- Struct names: `SRecord` (payload), `ListNode` (list node), `StudentList` (container)
- Field names: `sID`, `sName`, `sProg`, `sYear`, `sCGPA`, `sPhone`
- Pointer names: `front` (not `head`), `link` (not `next`)
- Counter name: `total` (not `nodeCount` or `count`)
- Comment style: plain `//` line comments only, no block or Doxygen style
- Function names: `addFront`, `addBack`, `addAt`, `remove`, `findByID`, `findByName`,
  `show`, `getTotal`, `selectionSort`
- Main: switch-case menu (not if-else chain)

## Destructor — Critical

`StudentList` destructor must traverse and `delete` every `ListNode`. This is especially
important for Member4 since n=30,000 with a slow Selection Sort means the program will
be held in memory for a long time during timing — leaking nodes across multiple runs will
accumulate and distort results.

## What Not To Do

- Do not use `std::list`, `std::vector`, or any STL container
- Do not use `std::string` for struct fields
- Do not use `link` as a variable name when you mean the `link` field (be explicit: `curr->link`)
- Do not implement Count by traversing the list each time — O(1) via `total`
- Do not skip the edge case verification before timing runs
- Do not copy code from Member1, Member2, or Member3
- Do not be surprised that Selection Sort at n=30,000 is slow — this is intentional and
  is the point of the comparison
