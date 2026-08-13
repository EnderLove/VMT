#ifndef COLOR_H 
#define COLOR_H

#include <fstream>
#include <iostream>

#include "vec3.h"

const double COLOR_R = 255.999; // COLOR RANGE

using color = vec3; 

inline void writeColor(std::ofstream& out, const color& pixelColor) {
    auto r = pixelColor.X();
    auto g = pixelColor.Y();
    auto b = pixelColor.Z();

    // Translation from [0, 1] to [0, 255]
    int rbyte = int(COLOR_R * r);
    int gbyte = int(COLOR_R * g);
    int bbyte = int(COLOR_R * b);

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif // COLOR_H!
