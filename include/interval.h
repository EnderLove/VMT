#ifndef INTERVAL_H
#define INTERVAL_H

#include "rtgeneral.h"

class Interval {
public:
    double min, max;

    Interval() : min(+infinity), max(-infinity) {}
    Interval(double min, double max) : min(min), max(max) {}

    Interval(const Interval &a, const Interval &b) {
        min = a.min <= b.min ? a.min : b.min;
        max = a.max >= b.max ? a.max : b.max;
    }

    double Size() const { return max - min; }

    bool Contains (double x) { return x >= min && x <= max; }
    bool Surrounds(double x) { return x >  min && x <  max; }

    double clamp(double x) const {
        if (x < min) return min;
        if (x > max) return max;
        return x;
    }

    Interval expand(double delta) const {
        double padding = delta / 2;
        return Interval(min - padding, max + padding);
    }

    static const Interval empty, universe;
};

#endif // INTERVAL_H!
