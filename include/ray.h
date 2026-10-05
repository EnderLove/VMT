#ifndef RAY_H 
#define RAY_H

#include "vec3.h"
class ray {
public:
    ray() {}

    ray(const vec3& origin, const vec3& direction, double time) : orig(origin), dir(direction), tm(time) {}
    ray(const vec3& origin, const vec3& direction) : orig(origin), dir(direction) {}

    const vec3& origin()    const { return orig; } // Immutable reference? 
    const vec3& direction() const { return dir;  }

    double time() const { return tm; }

    vec3 pointAt(double t) const { return orig + (dir * t); }

private:
    vec3 orig, dir;
    double tm;
};

#endif // RAY_H!
