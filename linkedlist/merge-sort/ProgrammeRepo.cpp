#include "ProgrammeRepo.hpp"
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>

ProgrammeRepo::ProgrammeRepo() : count(0) {}

static void trimNL(char* s) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
        s[--len] = '\0';
}

bool ProgrammeRepo::loadFromCSV(const char* filepath) {
    std::ifstream fin(filepath);
    if (!fin.is_open()) {
        printf("Cannot open %s\n", filepath);
        return false;
    }
    count = 0;
    char line[512];
    fin.getline(line, sizeof(line));
    while (fin.getline(line, sizeof(line)) && count < MAX_PROGRAMMES) {
        trimNL(line);
        if (line[0] == '\0')
            continue;
        Programme& p = data[count];
        char buf[512];
        strncpy(buf, line, 511);
        buf[511] = '\0';
        char* tok = strtok(buf, ",");
        if (!tok)
            continue;
        strncpy(p.programmeCode, tok, 7);
        p.programmeCode[7] = '\0';
        tok = strtok(nullptr, ",");
        if (!tok)
            continue;
        strncpy(p.programmeName, tok, 99);
        p.programmeName[99] = '\0';
        tok = strtok(nullptr, ",");
        if (!tok)
            continue;
        strncpy(p.faculty, tok, 79);
        p.faculty[79] = '\0';
        tok = strtok(nullptr, ",\r\n");
        if (!tok)
            continue;
        p.durationYears = atoi(tok);
        ++count;
    }
    fin.close();
    return true;
}

const char* ProgrammeRepo::getName(const char* code) const {
    for (int i = 0; i < count; ++i)
        if (strcmp(data[i].programmeCode, code) == 0)
            return data[i].programmeName;
    return "(Unknown)";
}

const char* ProgrammeRepo::getFaculty(const char* code) const {
    for (int i = 0; i < count; ++i)
        if (strcmp(data[i].programmeCode, code) == 0)
            return data[i].faculty;
    return "(Unknown)";
}
