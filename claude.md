# CLAUDE.md — StudentRecordSystem (Root)
# CT077-3-2-DSTR Lab Work #1 | Student Record Management System

## What This Project Is

A university C++ assignment requiring four independent Student Record Management System
implementations — two array-based, two linked list-based — each built and tested separately,
then later split into individual student submissions. This is a unified working repo first;
splitting and renaming to `<StudentID>_<Name>_CT077_LW1.cpp` convention happens later manually.

## Project Layout

```
/StudentRecordSystem
  CLAUDE.md                  ← you are here
  /datasets                  ← shared read-only input files, do not modify
    students_500.csv
    students_2000.csv
    students_8000.csv
    students_30000.csv
    programmes.csv
  /Member1                   ← Part A, Array, Bubble Sort
    CLAUDE.md
    Member1.cpp
    Member1.hpp
    README.md
    Makefile
  /Member2                   ← Part A, Array, Merge Sort
    CLAUDE.md
    Member2.cpp
    Member2.hpp
    README.md
    Makefile
  /Member3                   ← Part B, Linked List, Quick Sort
    CLAUDE.md
    Member3.cpp
    Member3.hpp
    README.md
    Makefile
  /Member4                   ← Part B, Linked List, Selection Sort
    CLAUDE.md
    Member4.cpp
    Member4.hpp
    README.md
    Makefile
  /shared_docs
    README.md
```

## Assignment Summary

| Member  | Part         | Data Structure | Sort Algorithm  | Extra Operations              |
|---------|------------- |----------------|-----------------|-------------------------------|
| Member1 | Part A       | Array          | Bubble Sort     | Binary Search (after sort)    |
| Member2 | Part A       | Array          | Merge Sort      | Binary Search (after sort)    |
| Member3 | Part B       | Linked List    | Quick Sort      | Insert at begin/end/position, Count |
| Member4 | Part B       | Linked List    | Selection Sort  | Insert at begin/end/position, Count |

## Absolute Constraints — Never Violate These

- **No STL containers** — `<vector>`, `<list>`, `<array>`, `<algorithm>`, `<stack>`,
  `<queue>`, `<map>`, `<set>`, `<string>` (as a container), etc. are all forbidden.
  Every data structure and algorithm must be built from scratch using raw pointers and
  primitive types. Use `<cstring>` for string ops if needed, but NOT `std::string` in
  the data structure itself — use `char[]` arrays or manual string handling.
  Exception: `<iostream>`, `<fstream>`, `<chrono>`, `<cmath>`, `<cstdlib>`, `<cstring>`,
  `<iomanip>`, `<climits>` are permitted as they are utilities, not containers.
- **No code sharing between member folders.** Each folder is treated as independently
  authored. Vary naming conventions, variable names, struct field names, comment styles,
  and code structure between folders. If you fix a bug in Member1, do NOT copy the fix
  to Member2–4 — find and fix the equivalent issue independently in each file.
- **C++ only** — no Python, no shell scripts, no code generators.
- **No platform-specific APIs** — code must compile with `g++ -std=c++17` on Linux/Mac
  and be portable to Visual Studio / CodeBlocks on Windows.

## Data Model (all members, must match CSV columns exactly)

```
StudentID      string   e.g. "TP154321" — unique, SHUFFLED in CSV, NOT sequential
FullName       string   e.g. "Ahmad Bin Ali"
ProgrammeCode  string   e.g. "CT101" — references programmes.csv
YearOfStudy    int      1 to the programme's DurationYears (1–4)
CGPA           float    valid range 0.0 to 4.0 inclusive
ContactNumber  string   Malaysian mobile format e.g. "012-3456789"
```

**Critical:** IDs are shuffled — NEVER assume input data is pre-sorted. Sort algorithms
must do real work. "Near start/middle/end of loaded data" means positional index in the
loaded array/list, not sorted order by ID.

## Dataset Files (reference from each member folder as `../datasets/<file>`)

| File                | Records | Purpose                                        |
|---------------------|---------|------------------------------------------------|
| students_500.csv    |     500 | Baseline — both O(n²) and O(n log n) fast      |
| students_2000.csv   |   2,000 | 4× — gap between algorithms begins to appear   |
| students_8000.csv   |   8,000 | 16× — gap clearly visible                      |
| students_30000.csv  |  30,000 | 60× — O(n²) dramatically slow                 |
| programmes.csv      |      25 | Reference table only                           |

## Test Sequence T1–T8 (per DATASET_README — follow this order exactly)

For each of the 4 dataset sizes, loaded fresh:

| Step | Operation         | Notes                                                              |
|------|-------------------|--------------------------------------------------------------------|
| T1   | Load              | Load all n records. Time it.                                       |
| T2   | Display           | Traverse and print all. Time it.                                   |
| T3   | Add               | Insert 10 new records. Average the time per insert.               |
| T4   | Search (Linear)   | Search 3 IDs: first row, middle row, last row of loaded data. Avg.|
| T5   | Sort              | Sort all n by CGPA ascending. Time it.                            |
| T6   | Search (Binary)   | Array only, on sorted data, same 3 IDs. Avg. Compare to T4.      |
| T7   | Delete            | Delete 10 records by StudentID. Average the time per delete.      |
| T8   | Count             | Linked List only. Time the count operation.                        |

## Edge Cases (from DATASET_README — use exactly these, do not invent others)

1. Search for `"TP000001"` — does not exist in any dataset, tests not-found path
2. Insert CGPA = `4.00` — maximum valid boundary
3. Insert CGPA = `1.00` — minimum valid boundary
4. Delete the same record twice — second attempt must fail gracefully
5. Search on an empty structure — must not crash
6. Insert 1 record, delete it, then display — tests empty-after-delete
7. Insert CGPA < 0.0 or > 4.0 — must be rejected, record not inserted
8. Insert duplicate StudentID — must be rejected
9. Malformed CSV row — skip it, log a warning, continue loading

## Error Handling Requirements (all members)

- Duplicate StudentID on Add → reject, print message, do not insert
- CGPA out of range on Add → reject, print message, do not insert
- Delete non-existent ID → print message, no crash
- Empty structure operations → handled gracefully, no undefined behavior
- Malformed CSV lines → skip with logged warning, loading continues

## Performance Output Format (match the assignment's Individual Performance Record)

Each member writes a `results_MemberN.txt` after the full T1–T8 run across all 4 sizes:

```
Operation            | n=500(us) | n=2000(us) | n=8000(us) | n=30000(us) | Growth_Ratio | Notes
Load                 |           |            |            |             |              |
Display All          |           |            |            |             |              |
Add / Insert         |           |            |            |             |              |
Search - Linear      |           |            |            |             |              |
Sort by CGPA         |           |            |            |             |              |
Search - Binary      |           |            |            |             | N/A for LL   |
Delete by StudentID  |           |            |            |             |              |
Count                |           |            |            |             | N/A for Array|
```

- Time unit: **microseconds (μs)** via `<chrono> high_resolution_clock`
- Growth_Ratio = time at n=2000 ÷ time at n=500 (for Sort, Linear Search, Binary Search)
- Do NOT fill in Big-O guesses — print raw ratios only; Big-O is derived manually by the student
- Memory usage estimate: also print approximate bytes used per dataset size

## Reference Big-O Growth Ratios (for the student to compare against their output)

| When n grows 4× (500→2000) | Expected ratio |
|----------------------------|---------------|
| O(1)                       | ≈ 1× (flat)   |
| O(log n)                   | ≈ 1.3× (flat) |
| O(n)                       | ≈ 4×           |
| O(n log n)                 | ≈ 4.9×         |
| O(n²)                      | ≈ 16×          |

## Compile and Test Protocol — Mandatory, Do Not Skip

For **each** member folder, in this exact order:

1. Compile: `g++ -std=c++17 -Wall -Wextra Member<N>.cpp -o Member<N>`
   Fix ALL warnings and errors before proceeding.

2. Run against `students_500.csv` first. Show actual console output, not expected output.

3. Run all edge cases listed above and show the actual program output for each one,
   confirming correct behavior.

4. If any edge case fails or crashes, fix the code and re-run from step 2.
   Do not proceed to full timing runs until all edge cases pass.

5. Only after steps 1–4 pass cleanly: run T1–T8 timing across all 4 dataset sizes.
   Show the real measured numbers in the results file.

6. A fix in one member file must be independently reproduced (not copy-pasted) in other
   member files if they have the same underlying issue.

## Known Ambiguity in the Assignment Brief

The brief's Part B required-operations list does NOT explicitly include Sort for linked
list members. However:
- The Algorithm Requirements section says every member must implement at least one sort.
- The group report's Cross-Member Comparison Table includes "Sort by CGPA" for all 4 members.

**Resolution:** Member3 and Member4 implement Sort (Quick Sort and Selection Sort
respectively) and include it in their timing runs. This is flagged in their source code
with a comment explaining the ambiguity and the interpretation taken.

## What Not To Do

- Do not use `std::sort`, `std::find`, `std::copy`, or any `<algorithm>` function
- Do not use `std::vector` or any STL container as an intermediate buffer during CSV loading
- Do not hardcode Big-O classifications in the results output
- Do not copy code between member folders to fix bugs
- Do not skip the compile-test-fix cycle and go straight to timing runs
- Do not assume dataset files are pre-sorted
- Do not invent edge cases beyond those listed in DATASET_README
