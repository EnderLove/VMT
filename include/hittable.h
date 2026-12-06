#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"
#include "interval.h"
#include "AABB.h"

class Material;

class HitRecord {
public:
    vec3 point;
    vec3 normal;
    std::shared_ptr<Material> material; // reference to the material of the object 
    double t;
    double u;
    double v;
    bool frontFace;

    void SetFaceNormal(const ray& ray, const vec3& outwardNormal){
        frontFace = dot(ray.direction(), outwardNormal) < 0;
        normal = frontFace ? outwardNormal : -outwardNormal;
    }
};

class Hittable {
public:
    virtual ~Hittable() = default;
    //virtual bool Hit(const ray& ray, double rayTMin, double rayTMax, HitRecord& record) const = 0;
    virtual bool Hit(const ray& ray, Interval rayT, HitRecord& record) const = 0;
    virtual aabb BoundingBox() const = 0;
};

#endif // HITTABLE_H!
