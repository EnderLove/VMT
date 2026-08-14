#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"

class HitRecord {
public:
    vec3 point;
    vec3 normal;
    double t;
};

class Hittable {
public:
    virtual ~Hittable() = default;
    virtual bool Hit(const ray& ray, double rayTMin, double rayTMax, HitRecord& record) const = 0;
};

#endif // HITTABLE_H!
