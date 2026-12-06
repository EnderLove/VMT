#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "interval.h"
#include "material.h"
#include "vec3.h"

class Sphere : public Hittable {
public:
    Sphere(const vec3& staticCenter, double radius, std::shared_ptr<Material>material) : 
        center(staticCenter, vec3(0, 0, 0)), radius(std::fmax(0, radius)), material(material), dynamic(false) {
            vec3 rvec = vec3(radius, radius, radius);
            bbox = aabb(staticCenter - rvec, staticCenter + rvec);
        }

    Sphere(const vec3& center1, const vec3& center2, double radius, std::shared_ptr<Material>material) : 
        center(center1, center2 - center1), radius(std::fmax(0, radius)), material(material), dynamic(true) {
            vec3 rvec = vec3(radius, radius, radius);
            aabb box1(center.pointAt(0) - rvec, center.pointAt(0) + rvec);
            aabb box2(center.pointAt(1) - rvec, center.pointAt(1) + rvec);
            bbox = aabb(box1, box2);
        }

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

    virtual aabb BoundingBox() const override { return bbox; }

private:
    ray center;
    double radius;
    std::shared_ptr<Material> material;
    bool dynamic;
    aabb bbox;
};

#endif // SPHERE_H!
