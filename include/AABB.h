#ifndef AABB_H
#define AABB_H

#include "vec3.h"
#include "ray.h"
#include "interval.h"

class aabb {
public: 
    Interval x, y, z; 

    aabb() {}
    aabb(const Interval &x, const Interval &y, const Interval &z) : x(x), y(y), z(z) {}

    aabb(const vec3& a, const vec3& b) {
        x = (a[0] <= b[0]) ? Interval(a[0], b[0]) : Interval(b[0], a[0]);
        y = (a[1] <= b[1]) ? Interval(a[1], b[1]) : Interval(b[1], a[1]);
        z = (a[2] <= b[2]) ? Interval(a[2], b[2]) : Interval(b[2], a[2]);
    }

    aabb(const aabb &box0, const aabb &box1) {
        x = Interval(box0.x, box1.x);
        y = Interval(box0.y, box1.y);
        z = Interval(box0.z, box1.z);
    }

    const Interval& AxisInterval(int n) const {
        if (n == 1) return y;
        if (n == 2) return z;
        return x;
    }

    bool hit(const ray& r, Interval ray_t) const {
        const vec3& rayOrig = r.origin();
        const vec3& rayDir  = r.direction();

        for (int axis = 0; axis < 3; axis++) {
            const Interval &ax = AxisInterval(axis);
            const double adinv = 1.0 / rayDir[axis];

            double t0 = (ax.min - rayOrig[axis]) * adinv;
            double t1 = (ax.max - rayOrig[axis]) * adinv;

            if (t0 < t1) {
                if (t0 > ray_t.min) ray_t.min = t0;
                if (t1 < ray_t.max) ray_t.max = t1;
            } else {
                if (t1 > ray_t.min) ray_t.min = t1;
                if (t0 < ray_t.max) ray_t.max = t0;
            }

            if (ray_t.max <= ray_t.min) return false;
        }
        return true;
    }

    int LongestAxis() const {
        if (x.Size() > y.Size()) {
            return x.Size() > z.Size() ? 0 : 2;
        }
        else
        {
            return y.Size() > z.Size() ? 1 : 2;
        }
    }

    static const aabb empty, universe;
};

inline const aabb aabb::empty    = aabb(Interval::empty   , Interval::empty   , Interval::empty   );
inline const aabb aabb::universe = aabb(Interval::universe, Interval::universe, Interval::universe);

#endif // AABB_H!