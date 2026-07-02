CT077-3-2-DSTR Lab Work #1
Member 4 -- Linked List | Merge Sort
======================================

DATA STRUCTURE : Singly linked list (dynamic, no size limit)
SORT ALGORITHM : Merge Sort  O(n log n)

FILES IN THIS FOLDER
--------------------
  main.cpp         -- Main program (menu-driven)
  LinkedList.hpp   -- Node struct + LinkedListManager class declaration
  LinkedList.cpp   -- Linked list operations (Bubble Sort + Merge Sort implementations)
  Student.hpp      -- Student struct
  Programme.hpp    -- Programme struct
  Timer.hpp        -- High-resolution timer
  ProgrammeRepo.hpp/.cpp -- Programme lookup table
  CSVLoader.hpp/.cpp     -- CSV parser
  programmes.csv         -- 25 programme records
  students_500.csv       -- 500 student records
  students_2000.csv      -- 2,000 student records
  students_8000.csv      -- 8,000 student records
  students_30000.csv     -- 30,000 student records

HOW TO BUILD
------------
  Open a terminal in this folder and run:
    g++ -std=c++17 -Wall -O2 ProgrammeRepo.cpp CSVLoader.cpp LinkedList.cpp main.cpp -o member4.exe

HOW TO RUN
----------
  member4.exe
  (The program looks for CSV files in the same directory.)

MENU OPTIONS
------------
  1  Load CSV
  2  Display All
  3  Insert at Head  O(1)
  4  Insert at End
  5  Insert at Position
  6  Delete by ID
  7  Sort by CGPA (Merge Sort O(n log n))
  8  Sort by ID   (Merge Sort -- required before binary search)
  9  Linear Search by ID  -- case-insensitive
  10 Linear Search by Name -- case-insensitive
  11 Binary Search by ID  -- case-insensitive; requires option 8 first
  12 Count nodes O(n)
  13 Save to CSV
  0  Exit

NOTES
-----
  - No STL containers used (no vector, list, array, algorithm, etc.)
  - Search is case-insensitive for both ID and Name fields
  - This folder is self-contained. No files outside this folder are needed.
