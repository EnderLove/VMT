#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"

#include <memory>
#include <vector>

class HittableList : public Hittable {
public:
    std::vector<std::shared_ptr<Hittable>> objects;

    HittableList() {}
    HittableList(std::shared_ptr<Hittable> object) { Add(object); }

    void Clear() { objects.clear(); }

    void Add(std::shared_ptr<Hittable> object) { // Hittable* object
        objects.push_back(object);
    }

    virtual bool Hit(const ray& ray, double rayTMin, double rayTMax, HitRecord& record) const override {
        HitRecord tempRec;
        bool hitAnything = false;
        auto closestSoFar = rayTMax;

        for (const auto& object : objects) {
            if (object->Hit(ray, rayTMin, closestSoFar, tempRec)) {
                hitAnything = true;
                closestSoFar = tempRec.t;
                record = tempRec;
            }
        }
        return hitAnything;
    }
};

#endif // HITTABLE_LIST_H
