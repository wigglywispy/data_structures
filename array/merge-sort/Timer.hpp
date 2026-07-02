#pragma once
#include <chrono>
struct Timer {
    std::chrono::high_resolution_clock::time_point startTime;
    void start() { startTime = std::chrono::high_resolution_clock::now(); }
    long long elapsedMicros() const {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration_cast<std::chrono::microseconds>(end - startTime).count();
    }
};