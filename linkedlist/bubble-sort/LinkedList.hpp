#pragma once
#include "Student.hpp"
#include "ProgrammeRepo.hpp"

struct Node {
    Student data;
    Node* next;
    explicit Node(const Student& s) : data(s), next(nullptr) {}
};

class LinkedListManager {
public:
    Node* head;
    bool sortedByID;
    bool sortedByCGPA;
    LinkedListManager();
    ~LinkedListManager();
    int  load(const char* filepath);
    void displayAll(const ProgrammeRepo& repo) const;
    void addAtHead(const Student& s);
    void addAtEnd(const Student& s);
    void addAtPosition(const Student& s, int pos);
    bool deleteById(const char* id);
    int  count() const;
    bool saveToCSV(const char* filepath, const ProgrammeRepo& repo) const;
    Node* linearSearchByID(const char* id) const;
    Node* linearSearchByName(const char* name) const;
    int   binarySearchByID(const char* id) const;
    void  bubbleSortByCGPA();
    void  bubbleSortByID();
private:
    void clear();
    void addAtHeadRaw(const Student& s);
    void invalidateIndex();
    mutable Node** idxCache;
    mutable int idxCacheSize;
    mutable bool idxValid;
};
