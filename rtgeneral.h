#ifndef RT_GENERAL_H
#define RT_GENERAL_H

#include <cmath>
#include <limits>
#include <iostream>
#include <memory>

#include "color.h"
#include "ray.h"
#include "vec3.h"

// Constants 
const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility functions 
inline double DegreesToRadians(double degree) { return degree * 0.01745329252; }

#endif // RT_GENERAL_H!
