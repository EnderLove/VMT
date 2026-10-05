#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "interval.h"
#include "material.h"
#include "vec3.h"

class Sphere : public Hittable {
public:
    Sphere(const vec3& staticCenter, double radius, Material* material) : 
        center(staticCenter, vec3(0, 0, 0)), radius(std::fmax(0, radius)), material(material), dynamic(false) {}
    Sphere(const vec3& center1, const vec3& center2, double radius, Material* material) : 
        center(center1, unitVec(center2 - center1)), radius(std::fmax(0, radius)), material(material), dynamic(true) {}

    virtual bool Hit(const ray& ray, Interval rayT, HitRecord& record) const override {
        vec3 currentCenter; 

        if (dynamic)
            currentCenter = ((ray.time() / 1) * center.direction()) + center.origin();
        else 
            currentCenter = center.pointAt(ray.time());

        vec3 oc = currentCenter - ray.origin();
        auto a = ray.direction().LengthSquared();
        auto h = dot(ray.direction(), oc);
        auto c = oc.LengthSquared() - radius * radius;

        auto discriminant = h * h - a * c;
        if (discriminant < 0) return false;

        auto sqrtd = std::sqrt(discriminant);

        auto root = (h - sqrtd) / a;

        if (!rayT.Surrounds(root)){
            root = (h + sqrtd) / a;
            if (!rayT.Surrounds(root)) return false;
        }

        record.t = root;
        record.point = ray.pointAt(record.t);
        vec3 outwardNormal = (record.point - currentCenter) / radius;
        record.SetFaceNormal(ray, outwardNormal);
        record.material = material;

        return true;
    }

private:
    ray center;
    double radius;
    Material* material;
    bool dynamic;
};

#endif // SPHERE_H!
