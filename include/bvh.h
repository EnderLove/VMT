#ifndef BVH_H
#define BVH_H

#include "AABB.h"
#include "hittable.h"
#include "hittable_list.h"

class BVHNode : public Hittable {
public:
    BVHNode(HittableList list) : BVHNode(list.objects, 0, list.objects.size()) {}
    
    BVHNode(std::vector<std::shared_ptr<Hittable>> &objects, size_t start, size_t end) {}

    virtual bool Hit(const ray& ray, Interval rayT, HitRecord& record) const override {
        if (!bbox.hit(ray, rayT)) return false;

        bool hitLeft  = left->Hit (ray, rayT, record);
        bool hitRight = right->Hit(ray, Interval(rayT.min, hitLeft ? record.t : rayT.max), record);

        return hitLeft || hitRight;
    } 
    
    virtual aabb BoundingBox() const override { return bbox; }

private:
    std::shared_ptr<Hittable> left;
    std::shared_ptr<Hittable> right;
    aabb bbox;
};


#endif // BVH_H!
