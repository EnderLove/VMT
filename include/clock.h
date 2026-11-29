#ifndef CLOCK_H 
#define CLOCK_H

#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#include <chrono>

#ifdef PLATFORM_LINUX
static uint64_t Counter() {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint64_t) now.tv_sec * UINT64_C(1000000000) + (uint64_t) now.tv_nsec;
}
#endif

#ifdef PLATFORM_WINDOWS
static uint64_t Counter() {
    std::chrono::steady_clock::time_point timePoint = std::chrono::steady_clock::now();
    std::chrono::nanoseconds actualTime = std::chrono::duration_cast<std::chrono::nanoseconds>(timePoint.time_since_epoch());
    return (uint64_t)actualTime.count();
}
#endif

#endif // CLOCK_H!