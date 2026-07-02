#include <cstdio>
#include <cstring>
#include "Student.hpp"
#include "Timer.hpp"
#include "ProgrammeRepo.hpp"
#include "CSVLoader.hpp"
#include "ArrayManager.hpp"

static void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void chooseCSV(char* fp) {
    printf("\n  1.students_500.csv  2.students_2000.csv  3.students_8000.csv  4.students_30000.csv  5.Custom\n  Choice: ");
    int ch;
    scanf("%d", &ch);
    clearInput();
    switch (ch) {
        case 1: strcpy(fp, "students_500.csv"); break;
        case 2: strcpy(fp, "students_2000.csv"); break;
        case 3: strcpy(fp, "students_8000.csv"); break;
        case 4: strcpy(fp, "students_30000.csv"); break;
        default:
            printf("  Path: ");
            scanf("%255s", fp);
            clearInput();
    }
}

static void promptStudent(Student& s) {
    printf("  Student ID   : ");
    scanf("%9s", s.studentID);
    clearInput();
    printf("  Full Name    : ");
    fgets(s.fullName, 100, stdin);
    int l = (int)strlen(s.fullName);
    if (l > 0 && s.fullName[l - 1] == '\n')
        s.fullName[l - 1] = '\0';
    printf("  Programme    : ");
    scanf("%7s", s.programmeCode);
    clearInput();
    printf("  Year of Study: ");
    scanf("%d", &s.yearOfStudy);
    clearInput();
    printf("  CGPA (0-4)   : ");
    scanf("%f", &s.cgpa);
    clearInput();
    printf("  Contact No   : ");
    scanf("%14s", s.contactNumber);
    clearInput();
}

int main() {
    ProgrammeRepo repo;
    if (!repo.loadFromCSV("programmes.csv"))
        printf("[Warning] programmes.csv not found.\n");
    else
        printf("Loaded %d programmes.\n", repo.count);

    ArrayManager* am = new ArrayManager();
    Timer timer;
    char fp[256] = "";
    bool run = true;

    while (run) {
        printf("\n====================================================\n");
        printf("  MEMBER 2 -- Array-Based | Sorting: Merge Sort\n");
        printf("====================================================\n");
        printf("  [records: %d]\n", am->getCount());
        printf("  1  Load CSV             2  Display All\n");
        printf("  3  Add Student          4  Delete by ID\n");
        printf("  5  Linear Search by ID  6  Linear Search by Name\n");
        printf("  7  Sort by CGPA (Merge Sort O(n log n))\n");
        printf("  8  Sort by ID   (Merge Sort - for binary search)\n");
        printf("  9  Binary Search by ID  10 Save to CSV\n");
        printf("  0  Exit\n");
        printf("  Choice: ");
        int ch;
        scanf("%d", &ch);
        clearInput();
        switch (ch) {
            case 0:
                run = false;
                break;
            case 1: {
                chooseCSV(fp);
                timer.start();
                int n = am->load(fp);
                long long us = timer.elapsedMicros();
                if (n < 0)
                    printf("  ERROR opening file.\n");
                else
                    printf("  Loaded %d records | Time: %lld us\n", n, us);
                break;
            }
            case 2: {
                timer.start();
                am->displayAll(repo);
                long long us = timer.elapsedMicros();
                printf("  Display time: %lld us\n", us);
                break;
            }
            case 3: {
                Student s;
                promptStudent(s);
                timer.start();
                bool ok = am->add(s);
                long long us = timer.elapsedMicros();
                printf("  %s | Time: %lld us\n", ok ? "Added." : "Failed.", us);
                break;
            }
            case 4: {
                char id[10];
                printf("  ID to delete: ");
                scanf("%9s", id);
                clearInput();
                timer.start();
                bool ok = am->deleteById(id);
                long long us = timer.elapsedMicros();
                printf("  %s | Time: %lld us\n", ok ? "Deleted." : "Not found.", us);
                break;
            }
            case 5: {
                char id[10];
                printf("  ID to search: ");
                scanf("%9s", id);
                clearInput();
                timer.start();
                int idx = am->linearSearchByID(id);
                long long us = timer.elapsedMicros();
                if (idx >= 0)
                    printf("  Found [%d]: %s | CGPA %.2f | %lld us\n", idx, am->data[idx].fullName, am->data[idx].cgpa, us);
                else
                    printf("  Not found. | Time: %lld us\n", us);
                break;
            }
            case 6: {
                char name[100];
                printf("  Name to search: ");
                fgets(name, 100, stdin);
                int l = (int)strlen(name);
                if (l > 0 && name[l - 1] == '\n')
                    name[l - 1] = '\0';
                timer.start();
                int idx = am->linearSearchByName(name);
                long long us = timer.elapsedMicros();
                if (idx >= 0)
                    printf("  Found [%d]: %s | CGPA %.2f | %lld us\n", idx, am->data[idx].studentID, am->data[idx].cgpa, us);
                else
                    printf("  Not found. | Time: %lld us\n", us);
                break;
            }
            case 7: {
                timer.start();
                am->mergeSortByCGPA();
                long long us = timer.elapsedMicros();
                printf("  Merge Sort by CGPA done | Time: %lld us\n", us);
                break;
            }
            case 8: {
                timer.start();
                am->mergeSortByID();
                long long us = timer.elapsedMicros();
                printf("  Merge Sort by ID done | Time: %lld us\n", us);
                break;
            }
            case 9: {
                if (!am->sortedByID) {
                    printf("  Sort by ID first (option 8).\n");
                    break;
                }
                char id[10];
                printf("  ID to search: ");
                scanf("%9s", id);
                clearInput();
                timer.start();
                int idx = am->binarySearchByID(id);
                long long us = timer.elapsedMicros();
                if (idx >= 0)
                    printf("  Found [%d]: %s | CGPA %.2f | %lld us\n", idx, am->data[idx].fullName, am->data[idx].cgpa, us);
                else
                    printf("  Not found. | Time: %lld us\n", us);
                break;
            }
            case 10: {
                char out[256];
                printf("  Output filename: ");
                scanf("%255s", out);
                clearInput();
                timer.start();
                bool ok = am->saveToCSV(out, repo);
                long long us = timer.elapsedMicros();
                printf("  %s | Time: %lld us\n", ok ? "Saved." : "Error saving.", us);
                break;
            }
            default:
                printf("  Invalid choice.\n");
        }
    }
    delete am;
    printf("Goodbye.\n");
    return 0;
}
