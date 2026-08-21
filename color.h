#ifndef COLOR_H 
#define COLOR_H

#include <fstream>
#include <iostream>

#include "vec3.h"
#include "interval.h"

const double COLOR_R = 256; // COLOR RANGE

using color = vec3; 

inline void writeColor(std::ofstream& out, const color& pixelColor) {
    auto r = pixelColor.X();
    auto g = pixelColor.Y();
    auto b = pixelColor.Z();

    // Translation from [0, 1] to [0, 255]
    
    static const Interval intensity(0.000, 0.999);

    int rbyte = int(COLOR_R * intensity.clamp(r));
    int gbyte = int(COLOR_R * intensity.clamp(g));
    int bbyte = int(COLOR_R * intensity.clamp(b));

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif // COLOR_H!
