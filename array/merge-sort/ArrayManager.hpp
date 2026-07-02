#pragma once
#include "Student.hpp"
#include "ProgrammeRepo.hpp"
const int ARRAY_CAPACITY = 35000;
class ArrayManager {
public:
    Student* data;
    int count;
    bool sortedByID;
    bool sortedByCGPA;
    ArrayManager();
    ~ArrayManager();
    int  load(const char* filepath);
    void displayAll(const ProgrammeRepo& repo) const;
    bool add(const Student& s);
    bool deleteById(const char* id);
    bool saveToCSV(const char* filepath, const ProgrammeRepo& repo) const;
    int  getCount() const { return count; }
    int  linearSearchByID(const char* id) const;
    int  linearSearchByName(const char* name) const;
    int  binarySearchByID(const char* id) const;
    void mergeSortByCGPA();
    void mergeSortByID();
};
