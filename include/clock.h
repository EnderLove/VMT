#ifndef CLOCK_H 
#define CLOCK_H

#include <stdlib.h>
#include <stdint.h>
#include <time.h>


#ifdef PLATFORM_LINUX
static uint64_t Counter() {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint64_t) now.tv_sec * UINT64_C(1000000000) + (uint64_t) now.tv_nsec;
}
#endif

#ifdef PLATFORM_WINDOWS
static uint64_t Counter() {
    return 0;
}
#endif

#endif // CLOCK_H!
