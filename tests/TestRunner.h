#pragma once

#include <iostream>


inline int g_testsRun = 0;
inline int g_testsFailed = 0;

#define CHECK(condition)                                                   \
    do {                                                                   \
        ++g_testsRun;                                                      \
        if (!(condition)) {                                                \
            ++g_testsFailed;                                               \
            std::cout << "  ECHEC " << __FILE__ << ":" << __LINE__ << "  " \
                      << #condition << "\n";                               \
        }                                                                  \
    } while (false)
