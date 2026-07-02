#include "LinkedList.hpp"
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

LinkedListManager::LinkedListManager() : head(nullptr), sortedByID(false), sortedByCGPA(false), idxCache(nullptr), idxCacheSize(0), idxValid(false) {}
LinkedListManager::~LinkedListManager() { clear(); }

void LinkedListManager::invalidateIndex() {
    delete[] idxCache;
    idxCache = nullptr;
    idxCacheSize = 0;
    idxValid = false;
}

void LinkedListManager::clear() {
    while (head) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    sortedByID = false;
    sortedByCGPA = false;
    invalidateIndex();
}

void LinkedListManager::addAtHeadRaw(const Student& s) {
    Node* node = new Node(s);
    node->next = head;
    head = node;
    sortedByID = false;
    sortedByCGPA = false;
}

int LinkedListManager::load(const char* filepath) {
    clear();
    Student* tmp = new Student[35000];
    int n = loadStudentsFromCSV(filepath, tmp, 35000);
    if (n < 0) {
        delete[] tmp;
        return -1;
    }
    for (int i = n - 1; i >= 0; --i) addAtHeadRaw(tmp[i]);
    delete[] tmp;
    invalidateIndex();
    return n;
}

void LinkedListManager::displayAll(const ProgrammeRepo& repo) const {
    if (!head) {
        printf("No records.\n");
        return;
    }
    printf("\n%-10s %-30s %-8s %4s %5s %-15s %-50s\n", "ID", "Name", "Prog", "Yr", "CGPA", "Contact", "Programme Name");
    printf("%-10s %-30s %-8s %4s %5s %-15s %-50s\n", "----------", "------------------------------", "--------", "----", "-----", "---------------", "--------------------------------------------------");
    const Node* c = head;
    int total = 0;
    while (c) {
        const Student& s = c->data;
        printf("%-10s %-30s %-8s %4d %5.2f %-15s %-50s\n", s.studentID, s.fullName, s.programmeCode, s.yearOfStudy, s.cgpa, s.contactNumber, repo.getName(s.programmeCode));
        c = c->next;
        ++total;
    }
    printf("\nTotal: %d records\n", total);
}

void LinkedListManager::addAtHead(const Student& s) {
    if (s.cgpa < 0.0f || s.cgpa > 4.0f) {
        printf("  [Rejected] CGPA %.2f is out of range (0.0-4.0).\n", s.cgpa);
        return;
    }
    if (linearSearchByID(s.studentID) != nullptr) {
        printf("  [Rejected] StudentID %s already exists.\n", s.studentID);
        return;
    }
    Node* node = new Node(s);
    node->next = head;
    head = node;
    sortedByID = false;
    sortedByCGPA = false;
    invalidateIndex();
}

void LinkedListManager::addAtEnd(const Student& s) {
    if (s.cgpa < 0.0f || s.cgpa > 4.0f) {
        printf("  [Rejected] CGPA %.2f is out of range (0.0-4.0).\n", s.cgpa);
        return;
    }
    if (linearSearchByID(s.studentID) != nullptr) {
        printf("  [Rejected] StudentID %s already exists.\n", s.studentID);
        return;
    }
    Node* node = new Node(s);
    if (!head) {
        head = node;
    } else {
        Node* c = head;
        while (c->next) c = c->next;
        c->next = node;
    }
    sortedByID = false;
    sortedByCGPA = false;
    invalidateIndex();
}

void LinkedListManager::addAtPosition(const Student& s, int pos) {
    if (s.cgpa < 0.0f || s.cgpa > 4.0f) {
        printf("  [Rejected] CGPA %.2f is out of range (0.0-4.0).\n", s.cgpa);
        return;
    }
    if (linearSearchByID(s.studentID) != nullptr) {
        printf("  [Rejected] StudentID %s already exists.\n", s.studentID);
        return;
    }
    if (pos <= 1 || !head) {
        Node* node = new Node(s);
        node->next = head;
        head = node;
        sortedByID = false;
        sortedByCGPA = false;
        invalidateIndex();
        return;
    }
    Node* node = new Node(s);
    Node* c = head;
    for (int i = 1; i < pos - 1 && c->next; ++i) c = c->next;
    node->next = c->next;
    c->next = node;
    sortedByID = false;
    sortedByCGPA = false;
    invalidateIndex();
}

bool LinkedListManager::deleteById(const char* id) {
    if (!head) return false;
    if (icmp(head->data.studentID, id) == 0) {
        Node* t = head;
        head = head->next;
        delete t;
        sortedByID = false;
        sortedByCGPA = false;
        invalidateIndex();
        return true;
    }
    Node* prev = head, *curr = head->next;
    while (curr) {
        if (icmp(curr->data.studentID, id) == 0) {
            prev->next = curr->next;
            delete curr;
            sortedByID = false;
            sortedByCGPA = false;
            invalidateIndex();
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

int LinkedListManager::count() const {
    int n = 0;
    const Node* c = head;
    while (c) {
        ++n;
        c = c->next;
    }
    return n;
}

bool LinkedListManager::saveToCSV(const char* filepath, const ProgrammeRepo& repo) const {
    std::ofstream fout(filepath);
    if (!fout.is_open()) return false;
    fout << "StudentID,FullName,ProgrammeCode,YearOfStudy,CGPA,ContactNumber,ProgrammeName\n";
    const Node* c = head;
    while (c) {
        const Student& s = c->data;
        fout << s.studentID << "," << s.fullName << "," << s.programmeCode << "," << s.yearOfStudy << "," << s.cgpa << "," << s.contactNumber << "," << repo.getName(s.programmeCode) << "\n";
        c = c->next;
    }
    fout.close();
    return true;
}

Node* LinkedListManager::linearSearchByID(const char* id) const {
    Node* c = head;
    while (c) {
        if (icmp(c->data.studentID, id) == 0) return c;
        c = c->next;
    }
    return nullptr;
}

Node* LinkedListManager::linearSearchByName(const char* name) const {
    Node* c = head;
    while (c) {
        if (icmp(c->data.fullName, name) == 0) return c;
        c = c->next;
    }
    return nullptr;
}

int LinkedListManager::binarySearchByID(const char* id) const {
    if (!idxValid) {
        delete[] idxCache;
        int n = count();
        idxCache = n > 0 ? new Node*[n] : nullptr;
        Node* c = head;
        for (int i = 0; i < n; ++i) {
            idxCache[i] = c;
            c = c->next;
        }
        idxCacheSize = n;
        idxValid = true;
    }
    int lo = 0, hi = idxCacheSize - 1, result = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int cmp = icmp(idxCache[mid]->data.studentID, id);
        if (cmp == 0) {
            result = mid;
            break;
        }
        if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return result;
}

void LinkedListManager::bubbleSortByCGPA() {
    if (!head || !head->next) return;
    bool sw = true;
    while (sw) {
        sw = false;
        Node* c = head;
        while (c->next) {
            if (c->data.cgpa > c->next->data.cgpa) {
                Student t = c->data;
                c->data = c->next->data;
                c->next->data = t;
                sw = true;
            }
            c = c->next;
        }
    }
    sortedByCGPA = true;
    sortedByID = false;
    invalidateIndex();
}

void LinkedListManager::bubbleSortByID() {
    if (!head || !head->next) return;
    bool sw = true;
    while (sw) {
        sw = false;
        Node* c = head;
        while (c->next) {
            if (strcmp(c->data.studentID, c->next->data.studentID) > 0) {
                Student t = c->data;
                c->data = c->next->data;
                c->next->data = t;
                sw = true;
            }
            c = c->next;
        }
    }
    sortedByID = true;
    sortedByCGPA = false;
    invalidateIndex();
}
