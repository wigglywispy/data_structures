#include "ArrayManager.hpp"
#include "CSVLoader.hpp"
#include <fstream>
#include <cstring>
#include <cctype>
#include <cstdio>

static int icmp(const char* a, const char* b) {
    while (*a && *b) {
        int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (d) return d;
        ++a;
        ++b;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

ArrayManager::ArrayManager() : data(new Student[ARRAY_CAPACITY]), count(0), sortedByID(false), sortedByCGPA(false) {}
ArrayManager::~ArrayManager() { delete[] data; }

int ArrayManager::load(const char* fp) {
    count = 0;
    sortedByID = false;
    sortedByCGPA = false;
    int n = loadStudentsFromCSV(fp, data, ARRAY_CAPACITY);
    if (n > 0) count = n;
    return n;
}

void ArrayManager::displayAll(const ProgrammeRepo& repo) const {
    if (count == 0) {
        printf("No records.\n");
        return;
    }
    printf("\n%-10s %-30s %-8s %4s %5s %-15s %-50s\n", "ID", "Name", "Prog", "Yr", "CGPA", "Contact", "Programme Name");
    printf("%-10s %-30s %-8s %4s %5s %-15s %-50s\n", "----------", "------------------------------", "--------", "----", "-----", "---------------", "--------------------------------------------------");
    for (int i = 0; i < count; ++i) {
        const Student& s = data[i];
        printf("%-10s %-30s %-8s %4d %5.2f %-15s %-50s\n", s.studentID, s.fullName, s.programmeCode, s.yearOfStudy, s.cgpa, s.contactNumber, repo.getName(s.programmeCode));
    }
    printf("\nTotal: %d records\n", count);
}

bool ArrayManager::add(const Student& s) {
    if (s.cgpa < 0.0f || s.cgpa > 4.0f) {
        printf("Invalid CGPA.\n");
        return false;
    }
    if (linearSearchByID(s.studentID) >= 0) {
        printf("Duplicate StudentID.\n");
        return false;
    }
    if (count >= ARRAY_CAPACITY) {
        printf("Array full.\n");
        return false;
    }
    data[count++] = s;
    sortedByID = false;
    sortedByCGPA = false;
    return true;
}

bool ArrayManager::deleteById(const char* id) {
    int idx = linearSearchByID(id);
    if (idx < 0) return false;
    for (int i = idx; i < count - 1; ++i) data[i] = data[i + 1];
    --count;
    sortedByID = false;
    sortedByCGPA = false;
    return true;
}

bool ArrayManager::saveToCSV(const char* fp, const ProgrammeRepo& repo) const {
    std::ofstream fout(fp);
    if (!fout.is_open()) return false;
    fout << "StudentID,FullName,ProgrammeCode,YearOfStudy,CGPA,ContactNumber,ProgrammeName\n";
    for (int i = 0; i < count; ++i) {
        const Student& s = data[i];
        fout << s.studentID << "," << s.fullName << "," << s.programmeCode << "," << s.yearOfStudy << "," << s.cgpa << "," << s.contactNumber << "," << repo.getName(s.programmeCode) << "\n";
    }
    fout.close();
    return true;
}

int ArrayManager::linearSearchByID(const char* id) const {
    for (int i = 0; i < count; ++i)
        if (icmp(data[i].studentID, id) == 0) return i;
    return -1;
}

int ArrayManager::linearSearchByName(const char* name) const {
    for (int i = 0; i < count; ++i)
        if (icmp(data[i].fullName, name) == 0) return i;
    return -1;
}

int ArrayManager::binarySearchByID(const char* id) const {
    if (!sortedByID) printf("[Warning] Sort by ID first for accurate binary search.\n");
    int lo = 0, hi = count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int c = icmp(data[mid].studentID, id);
        if (c == 0) return mid;
        if (c < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

void ArrayManager::bubbleSortByCGPA() {
    for (int i = 0; i < count - 1; ++i) {
        bool sw = false;
        for (int j = 0; j < count - 1 - i; ++j) {
            if (data[j].cgpa > data[j + 1].cgpa) {
                Student t = data[j];
                data[j] = data[j + 1];
                data[j + 1] = t;
                sw = true;
            }
        }
        if (!sw) break;
    }
    sortedByCGPA = true;
    sortedByID = false;
}

void ArrayManager::bubbleSortByID() {
    for (int i = 0; i < count - 1; ++i) {
        bool sw = false;
        for (int j = 0; j < count - 1 - i; ++j) {
            if (strcmp(data[j].studentID, data[j + 1].studentID) > 0) {
                Student t = data[j];
                data[j] = data[j + 1];
                data[j + 1] = t;
                sw = true;
            }
        }
        if (!sw) break;
    }
    sortedByID = true;
    sortedByCGPA = false;
}
