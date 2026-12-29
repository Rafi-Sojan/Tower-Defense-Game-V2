#pragma once
#include <iostream>

inline int failures = 0;

inline void check(bool passed, const char* message)
{
    if (!passed) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}
