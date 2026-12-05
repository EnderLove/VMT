#ifndef COLOR_H 
#define COLOR_H

#include <fstream>
#include <iostream>

#include "vec3.h"
#include "interval.h"

const double COLOR_R = 256; // COLOR RANGE

using color = vec3; 

inline uint32_t rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
    return (static_cast<uint32_t>(r) << 24) |
        (static_cast<uint32_t>(g) << 16) |
        (static_cast<uint32_t>(b) << 8) |
        static_cast<uint32_t>(a);
}

inline double linearToGamma(double linearComponent) {
    if (linearComponent > 0) return std::sqrt(linearComponent);
    return 0;
}

inline void writeColor(std::ofstream& out, const color& pixelColor) {
    auto r = pixelColor.X();
    auto g = pixelColor.Y();
    auto b = pixelColor.Z();

    r = linearToGamma(r);
    g = linearToGamma(g);
    b = linearToGamma(b);

    // Translation from [0, 1] to [0, 255]
    static const Interval intensity(0.000, 0.999);

    int rbyte = int(COLOR_R * intensity.clamp(r));
    int gbyte = int(COLOR_R * intensity.clamp(g));
    int bbyte = int(COLOR_R * intensity.clamp(b));

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

inline uint32_t writeColor(const color& pixelColor) {
    auto r = pixelColor.X();
    auto g = pixelColor.Y();
    auto b = pixelColor.Z();

    r = linearToGamma(r);
    g = linearToGamma(g);
    b = linearToGamma(b);

    // Translation from [0, 1] to [0, 255]
    static const Interval intensity(0.000, 0.999);

    int rbyte = int(COLOR_R * intensity.clamp(r));
    int gbyte = int(COLOR_R * intensity.clamp(g));
    int bbyte = int(COLOR_R * intensity.clamp(b));

    return rgba(rbyte, gbyte, bbyte);
}

#endif // COLOR_H!