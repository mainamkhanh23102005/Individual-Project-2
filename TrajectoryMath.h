#pragma once
#include "Line3D.h"
#include <cmath>
#include <iostream>

using namespace std;

class TrajectoryMath {
protected:
    // Floating point math is never exact (e.g., 0.000000001 instead of 0). 
    // This tolerance gives us a tiny margin of error so our checks actually work.
    double safetyTolerance; 

public:
    TrajectoryMath() : safetyTolerance(0.01) {}
    virtual ~TrajectoryMath() {}

    virtual bool isPathSafe() const = 0;

    // Cross Product math! If the magnitude of the cross product is zero 
    // (or close enough based on our tolerance), the lines are parallel.
    bool isParallel(double dx1, double dy1, double dz1, double dx2, double dy2, double dz2) const {
        double crossX = (dy1 * dz2) - (dz1 * dy2);
        double crossY = (dz1 * dx2) - (dx1 * dz2);
        double crossZ = (dx1 * dy2) - (dy1 * dx2);
        double magnitude = sqrt(crossX*crossX + crossY*crossY + crossZ*crossZ);
        return magnitude <= safetyTolerance;
    }

    // Dot Product math! If the dot product of two vectors is zero, 
    // it means they are intersecting at exactly a 90-degree right angle.
    bool isPerpendicular(double dx1, double dy1, double dz1, double dx2, double dy2, double dz2) const {
        double dotProduct = (dx1 * dx2) + (dy1 * dy2) + (dz1 * dz2);
        return abs(dotProduct) <= safetyTolerance;
    }
};