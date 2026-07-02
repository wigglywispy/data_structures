#include "CSVLoader.hpp"
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>

static void trimCRLF(char* s) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
        s[--len] = '\0';
}

static bool parseLine(const char* line, Student& s) {
    char buf[512];
    strncpy(buf, line, 511);
    buf[511] = '\0';
    char* tok = strtok(buf, ",");
    if (!tok)
        return false;
    strncpy(s.studentID, tok, 9);
    s.studentID[9] = '\0';
    tok = strtok(nullptr, ",");
    if (!tok)
        return false;
    strncpy(s.fullName, tok, 99);
    s.fullName[99] = '\0';
    tok = strtok(nullptr, ",");
    if (!tok)
        return false;
    strncpy(s.programmeCode, tok, 7);
    s.programmeCode[7] = '\0';
    tok = strtok(nullptr, ",");
    if (!tok)
        return false;
    s.yearOfStudy = atoi(tok);
    tok = strtok(nullptr, ",");
    if (!tok)
        return false;
    s.cgpa = (float)atof(tok);
    tok = strtok(nullptr, ",\r\n");
    if (!tok)
        return false;
    strncpy(s.contactNumber, tok, 14);
    s.contactNumber[14] = '\0';
    return true;
}

int loadStudentsFromCSV(const char* filepath, Student* arr, int maxSize) {
    std::ifstream fin(filepath);
    if (!fin.is_open()) {
        printf("Cannot open %s\n", filepath);
        return -1;
    }
    char line[512];
    fin.getline(line, sizeof(line));
    int loaded = 0;
    int rowNum = 1;
    while (fin.getline(line, sizeof(line)) && loaded < maxSize) {
        ++rowNum;
        trimCRLF(line);
        if (line[0] == '\0')
            continue;
        if (parseLine(line, arr[loaded]))
            ++loaded;
        else
            printf("[Warning] Skipping malformed CSV row %d: %s\n", rowNum, line);
    }
    fin.close();
    return loaded;
}
