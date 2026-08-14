#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "vec3.h"

class Sphere : public Hittable {
public:
    Sphere(const vec3& center, double radius) : center(center), radius(std::fmax(0, radius)) {}

    virtual bool Hit(const ray& ray, double rayTMin, double rayTMax, HitRecord& record) const override {
        vec3 oc = center - ray.origin();
        auto a = ray.direction().LengthSquared();
        auto h = dot(ray.direction(), oc);
        auto c = oc.LengthSquared() - radius * radius;

        auto discriminant = h * h - a * c;
        if (discriminant < 0) return false;

        auto sqrtd = std::sqrt(discriminant);

        auto root = (h - sqrtd) / a;

        if (root <= rayTMin || rayTMax <= root){
            root = (h + sqrtd) / a;
            if (root <= rayTMin || rayTMax <= root) return false;
        }

        record.t = root;
        record.point = ray.pointAt(record.t);
        vec3 outwardNormal = (record.point - center) / radius;
        record.SetFaceNormal(ray, outwardNormal);

        return true;
    }

private:
    vec3 center;
    double radius;
};

#endif // SPHERE_H!
