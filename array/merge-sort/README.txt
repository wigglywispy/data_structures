CT077-3-2-DSTR Lab Work #1
Member 2 -- Array-Based | Merge Sort
======================================

DATA STRUCTURE : Fixed-size array (capacity 35,000)
SORT ALGORITHM : Merge Sort  O(n log n)

FILES IN THIS FOLDER
--------------------
  main.cpp         -- Main program (menu-driven)
  ArrayManager.hpp -- Array class declaration
  ArrayManager.cpp -- Array operations (Bubble Sort + Merge Sort implementations)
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
    g++ -std=c++17 -Wall -O2 ProgrammeRepo.cpp CSVLoader.cpp ArrayManager.cpp main.cpp -o member2.exe

HOW TO RUN
----------
  member2.exe
  (The program looks for CSV files in the same directory.)

MENU OPTIONS
------------
  1  Load CSV             -- load a dataset file
  2  Display All          -- print all records
  3  Add Student          -- insert a new record
  4  Delete by ID         -- remove a record
  5  Linear Search by ID  -- case-insensitive (e.g. tp112399 finds TP112399)
  6  Linear Search by Name -- case-insensitive (e.g. farah finds Farah binti Ismail)
  7  Sort by CGPA (Merge Sort O(n log n))
  8  Sort by ID   (Merge Sort -- required before binary search)
  9  Binary Search by ID  -- case-insensitive; requires option 8 first
  10 Save to CSV
  0  Exit

NOTES
-----
  - No STL containers used (no vector, list, array, algorithm, etc.)
  - Search is case-insensitive for both ID and Name fields
  - This folder is self-contained. No files outside this folder are needed.
