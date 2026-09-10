#ifndef INTERVAL_H
#define INTERVAL_H

#include "constants.h"

// A one-dimensional interval [min, max].
class interval
{
public:
    double min, max;

    // Empty interval: min > max (+infinity, -infinity) so any comparison against it is false.
    interval() : min(+infinity), max(-infinity) {}

    interval(double min, double max) : min(min), max(max) {}

    // Union of two intervals.
    interval(const interval &a, const interval &b)
    {
        min = a.min <= b.min ? a.min : b.min;
        max = a.max >= b.max ? a.max : b.max;
    }

    double size() const
    {
        return max - min;
    }

    bool contains(double x) const
    {
        return min <= x && x <= max;
    }

    bool surrounds(double x) const
    {
        return min < x && x < max;
    }

    double clamp(double x) const
    {
        if (x < min)
            return min;
        if (x > max)
            return max;
        return x;
    }

    interval expand(double delta) const
    {
        auto padding = delta / 2;
        return interval(min - padding, max + padding);
    }

    static const interval empty;
    static const interval universe;
};

inline const interval interval::empty = interval(+infinity, -infinity);
inline const interval interval::universe = interval(-infinity, +infinity);

inline interval operator+(const interval &ival, double displacement)
{
    return interval(ival.min + displacement, ival.max + displacement);
}

inline interval operator+(double displacement, const interval &ival)
{
    return ival + displacement;
}

#endif
