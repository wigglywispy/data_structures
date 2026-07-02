#pragma once
#include "Programme.hpp"
const int MAX_PROGRAMMES = 30;
class ProgrammeRepo {
public:
    Programme data[MAX_PROGRAMMES];
    int count;
    ProgrammeRepo();
    bool loadFromCSV(const char* filepath);
    const char* getName(const char* code) const;
    const char* getFaculty(const char* code) const;
};