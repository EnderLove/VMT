#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"
#include "interval.h"

#include <memory>
#include <vector>

class HittableList : public Hittable {
public:
    std::vector<std::shared_ptr<Hittable>> objects; // Hittable*

    HittableList() {}
    HittableList(std::shared_ptr<Hittable> object) { Add(object); }

    void Clear() { objects.clear(); }

    void Add(std::shared_ptr<Hittable> object) { // Hittable* object
        objects.push_back(object);
        bbox = aabb(bbox, object->BoundingBox());
    }

    virtual bool Hit(const ray& ray, Interval rayT, HitRecord& record) const override {
        HitRecord tempRec;
        bool hitAnything = false;
        auto closestSoFar = rayT.max;

        for (const auto& object : objects) {
            if (object->Hit(ray, Interval(rayT.min, closestSoFar) , tempRec)) {
                hitAnything = true;
                closestSoFar = tempRec.t;
                record = tempRec;
            }
        }
        return hitAnything;
    }

    virtual aabb BoundingBox() const override { return bbox; }

private:
    aabb bbox;
};

#endif // HITTABLE_LIST_H
