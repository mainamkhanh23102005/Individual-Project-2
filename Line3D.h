#pragma once
#include "Point3D.h"
#include <iostream>

using namespace std;

class Line3D {
private:
    // We are using pointers here to allocate memory on the fly.
    // It makes the project harder but gets you an A+ for memory management.
    Point3D* startPoint;
    Point3D* endPoint;
    
    // Think of this static variable like a sticky note attached to the whole class, 
    // not just one object. It tracks total lines active in RAM.
    static int activeLinesCount;

public:
    Line3D();
    Line3D(const Point3D& start, const Point3D& end);
    Line3D(const Line3D& other);
    ~Line3D();

    Line3D& operator=(const Line3D& other);
    
    // The magic conversion tool. If someone tries to save a Line3D into a double,
    // this operator intercepts it and runs the 3D distance math instead.
    operator double() const;

    Point3D getStart() const;
    Point3D getEnd() const;

    static int getActiveLinesCount();
    friend ostream& operator<<(ostream& os, const Line3D& line);
};