#ifndef BVH_H
#define BVH_H

#include "AABB.h"
#include "hittable.h"
#include "hittable_list.h"
#include <algorithm>

class BVHNode : public Hittable {
public:
    BVHNode(HittableList list) : BVHNode(list.objects, 0, list.objects.size()) {}  // Takes the list, start = 0, end = objects.size()
    
    BVHNode(std::vector<std::shared_ptr<Hittable>> &objects, size_t start, size_t end) {
        bbox = aabb::empty;

        for (size_t objectIndex = start; objectIndex < end; objectIndex++)
            bbox = aabb(bbox, objects[objectIndex]->BoundingBox());

        int axis = bbox.LongestAxis();
   
        bool (*comparator)(std::shared_ptr<Hittable>, std::shared_ptr<Hittable>) = (axis == 0) ? BoxXCompare : (axis == 1) ? BoxYCompare : BoxZCompare;

        size_t objectSpan = end - start; // 10 ( 10 - 0 )

        if (objectSpan == 1) {
            left = right = objects[start];
        }
        else if (objectSpan == 2) {
            left  = objects[start];
            right = objects[start + 1];
        }
        else {
            std::sort(std::begin(objects) + start, std::begin(objects) + end, comparator);

            auto mid = start + objectSpan / 2;
            left  = std::make_shared<BVHNode>(objects, start, mid);
            right = std::make_shared<BVHNode>(objects, mid  , end);
        }

        bbox = aabb(left->BoundingBox(), right->BoundingBox());
    }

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

    static bool BoxCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b, int axisIndex) {
        auto aAxisInterval = a->BoundingBox().AxisInterval(axisIndex);
        auto bAxisInterval = b->BoundingBox().AxisInterval(axisIndex);
        return aAxisInterval.min < bAxisInterval.min;
    }

    static bool BoxXCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
        return BoxCompare(a, b, 0);
    }
    static bool BoxYCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
        return BoxCompare(a, b, 1);
    }
    static bool BoxZCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
        return BoxCompare(a, b, 2);
    }

};

#endif // BVH_H!