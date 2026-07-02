# CLAUDE.md — Member3
# CT077-3-2-DSTR Lab Work #1 | Part B: Linked List | Quick Sort

## This Member's Identity

- **Part:** B — Linked List-Based Implementation
- **Sort Algorithm:** Quick Sort → expected O(n log n), growth ratio ≈ 4.9× when n goes 500→2000
- **Search Algorithm:** Linear Search only (by ID and by Name) — Binary Search is N/A
- **Extra Operations:** Insert at beginning / end / position, Count
- **Files:** `Member3.cpp`, `Member3.hpp`, `README.md`, `Makefile`
- **Output:** `results_Member3.txt`

## What to Build

A singly linked list student record system built entirely from scratch with raw Node pointers.
No `std::list`, no STL containers of any kind.

### Node and List Design

Define in `Member3.hpp`:

```cpp
struct Info {               // the data payload (different name from Members 1 & 2)
    char studentID[12];
    char fullName[100];
    char progCode[10];
    int  yearOfStudy;
    float cgpa;
    char phone[15];
};

struct Node {
    Info data;
    Node* next;
};

class LinkedList {
private:
    Node* head;
    int   nodeCount;        // maintain a running count for O(1) Count operation
public:
    LinkedList();
    ~LinkedList();          // must free all nodes — no memory leaks
    // ... operations ...
};
```

Use `char[]` for all string fields — no `std::string` as stored types.

### Required Operations

| Operation          | Specification                                                       |
|--------------------|---------------------------------------------------------------------|
| Insert at Begin    | Create new node, set next = head, head = new node. O(1).           |
| Insert at End      | Traverse to last node, append. O(n).                               |
| Insert at Position | Insert before the node at index `pos` (0-indexed). O(n). Handle out-of-range gracefully. |
| Delete             | Remove node by StudentID. Free the node. Reject if not found.      |
| Search by ID       | Linear scan from head. Return pointer to node or nullptr.           |
| Search by Name     | Linear scan from head. Return pointer to node or nullptr.           |
| Display            | Traverse from head and print all records.                           |
| Count              | Return nodeCount (maintained as running total, not re-counted). O(1). |
| Sort by CGPA       | Quick Sort on the linked list. See Sort Note below.                 |

### Sort Note (Ambiguous Requirement — Flag This)

The assignment's Part B required-operations list does NOT explicitly include Sort.
However, the Algorithm Requirements section mandates every member implement at least one
sort algorithm, and the group report's Cross-Member Comparison Table includes "Sort by CGPA"
for all four members. Member3 therefore implements Quick Sort on the linked list.

Add this comment at the top of the sort function:
```cpp
// NOTE: Sort is not explicitly listed in Part B's required operations, but is implemented
// here per the Algorithm Requirements section and the group comparison table requirement.
// Quick Sort is implemented by swapping node DATA (not relinking pointers) for simplicity.
```

### Quick Sort on Linked List

Two valid approaches — choose one and be consistent:
1. **Data swap approach:** Find the last node for the tail pointer, use head/tail as pivot
   boundaries, swap `Info` structs (not pointers) during partition. Simpler to implement correctly.
2. **Pointer relinking approach:** More complex but demonstrates deeper understanding.

Recommended: use the **data swap approach** for correctness. The sort is still genuinely
Quick Sort by algorithm — the swap target is data, not pointers.

## CSV Loading

- Path: `../datasets/students_500.csv` etc. (relative from Member3 folder)
- Use `fstream` with `char[]` buffers only — no `std::string`, no STL parsing
- Insert each valid record at the END of the list during loading (for consistent ordering
  that matches "first/middle/last row" in T4 search)
- Skip malformed rows, print warning, continue
- No crash on bad input

## Timing (T1–T8 sequence — see root CLAUDE.md for full spec)

```cpp
#include <chrono>
auto begin = std::chrono::high_resolution_clock::now();
// ... operation ...
auto finish = std::chrono::high_resolution_clock::now();
long long us = std::chrono::duration_cast<std::chrono::microseconds>(finish - begin).count();
```

- Unit: **microseconds**
- T3 Add: insert 10 NEW records at the END (IDs "TP777701"–"TP777710"), average the time
- T4 Linear Search: get first/middle/last StudentID by traversing to those positions in the list
- T6 Search Binary: N/A — print "N/A (no random access in linked list)" in results
- T7 Delete: delete the same 10 records added in T3, average the time
- T8 Count: call Count() and time it — should be O(1) since nodeCount is maintained
- Reload fresh from CSV at the start of each dataset size run (delete all nodes, re-insert)

## Edge Cases to Test and Verify

Run these and confirm actual output before doing timing runs:

1. Search `"TP000001"` → must print "not found", not crash
2. Insert CGPA = `4.00` → must succeed
3. Insert CGPA = `1.00` → must succeed
4. Insert CGPA = `4.01` → must be rejected with error message
5. Insert CGPA = `-0.01` → must be rejected with error message
6. Insert duplicate StudentID → must be rejected
7. Delete a record, then delete same ID again → second must fail gracefully
8. Search on empty list (head == nullptr) → must not crash
9. Insert 1 record, delete it, Display → must show empty state message
10. Insert at position 0 on empty list → must succeed (becomes head)
11. Insert at position beyond list length → must handle gracefully (e.g. insert at end)
12. Feed a CSV with a malformed row → skip it, print warning, continue

## Memory Estimate

Linked list has dynamic per-node allocation (no pre-allocated block):
```
Memory per node: sizeof(Node) bytes  [includes Info + next pointer]
Total at n=500:   sizeof(Node) * 500
Total at n=2000:  sizeof(Node) * 2000
Total at n=8000:  sizeof(Node) * 8000
Total at n=30000: sizeof(Node) * 30000
```
Note: unlike the array, there is no over-allocation (no capacity > size padding), but
there IS per-node pointer overhead (`next` pointer per node). Call this out in results.

## Results File Format

Write `results_Member3.txt` after all 4 dataset runs:

```
=== Member3: Linked List + Quick Sort — Performance Results ===
Measurement unit: microseconds (us)

Operation            | n=500    | n=2000   | n=8000   | n=30000  | Ratio(2000/500) | Notes
---------------------|----------|----------|----------|----------|-----------------|------
T1 Load              |          |          |          |          |                 | Inserts at end
T2 Display All       |          |          |          |          |                 |
T3 Insert(end,avg/10)|          |          |          |          |                 |
T4 Search-Linear(avg)|          |          |          |          |                 |
T5 Sort (Quick)      |          |          |          |          |                 |
T6 Search-Binary     | N/A      | N/A      | N/A      | N/A      | N/A             | No random access
T7 Delete (avg/10)   |          |          |          |          |                 |
T8 Count             |          |          |          |          |                 | O(1) - maintained

Memory Estimate:
  n=500:    ___ bytes (sizeof(Node) = ___ bytes, no overhead beyond node count)
  n=2000:   ___ bytes
  n=8000:   ___ bytes
  n=30000:  ___ bytes

Growth Ratio Analysis (for student to derive Big-O):
  Sort (Quick)     : n=2000 time ÷ n=500 time = ___x  (O(n log n) expected ≈ 4.9x)
  Search - Linear  : n=2000 time ÷ n=500 time = ___x  (O(n) expected ≈ 4x)
  Count            : n=2000 time ÷ n=500 time = ___x  (O(1) expected ≈ flat)
```

Do NOT fill in the Big-O column — leave blank for the student to derive.

## Compile Command

```
g++ -std=c++17 -Wall -Wextra Member3.cpp -o Member3
```

## Style Notes (to differentiate from other members)

- Struct names: `Info` (payload), `Node` (list node), `LinkedList` (container)
- Field names in Info: `studentID`, `fullName`, `progCode`, `yearOfStudy`, `cgpa`, `phone`
- Comment style: Doxygen-style `/** ... */` block comments at function level
- Function names: `insertAtBegin`, `insertAtEnd`, `insertAtPos`, `deleteNode`,
  `linearSearch`, `displayList`, `countNodes`, `quickSort`
- Main: function-based menu (separate `void showMenu()` function, not inline in main)

## Destructor — Critical

The `LinkedList` destructor MUST traverse and `delete` every node. Memory leaks will
cause issues during repeated test runs (loading 30,000 records multiple times in one
session). Verify with a manual trace or Valgrind if available.

## What Not To Do

- Do not use `std::list`, `std::vector`, or any STL container
- Do not use `std::string` for struct fields
- Do not attempt Binary Search on the linked list
- Do not maintain count by calling a full traversal O(n) — keep it O(1) via `nodeCount`
- Do not skip the edge case verification before timing runs
- Do not copy code from Member1, Member2, or Member4
