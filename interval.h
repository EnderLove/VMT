#ifndef INTERVAL_H
#define INTERVAL_H

#include "rtgeneral.h"

class Interval {
public:
    double min, max;

    Interval() : min(+infinity), max(-infinity) {}
    Interval(double min, double max) : min(min), max(max) {}

    double Size() { return max - min; }

    bool Contains (double x) { return x >= min && x <= max; }
    bool Surrounds(double x) { return x >  min && x <  max; }

    double clamp(double x) const {
        if (x < min) return min;
        if (x > max) return max;
        return x;
    }

    static const Interval empty, universe;
};

const Interval Interval::empty    = Interval(+infinity, -infinity);
const Interval Interval::universe = Interval(-infinity, +infinity);

#endif // INTERVAL_H!
