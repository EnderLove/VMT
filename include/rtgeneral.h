#ifndef RT_GENERAL_H
#define RT_GENERAL_H

#include <cmath>
#include <cstdlib>
#include <limits>
#include <iostream>
#include <memory>

// Constants 
const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility functions 
inline double DegreesToRadians(double degree) { return degree * 0.01745329252; }

inline double RandomDouble(){ return std::rand() / (RAND_MAX + 1.0); }

inline double RandomDouble(double min, double max){
    return min + (max - min) * RandomDouble();
}

inline int RandomInt(int min, int max) {
    return int(RandomDouble(min, max + 1));
}

#endif // RT_GENERAL_H!