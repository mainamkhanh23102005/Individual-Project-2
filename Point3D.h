#pragma once
#include <iostream>

using namespace std;

class Point3D {
private:
    // We keep coordinates private so no outside code can mess with them directly.
    double x, y, z;
public:
    Point3D();
    Point3D(double x, double y, double z);

    // The 'const' keyword here is a promise to the compiler that calling 
    // these getters will NEVER accidentally change the coordinates.
    double getX() const;
    double getY() const;
    double getZ() const;
    void setCoordinates(double x, double y, double z);

    bool operator==(const Point3D& other) const;
    
    // We make this a 'friend' because 'cout' isn't part of our class, 
    // but we want it to be able to peek at our private x,y,z variables to print them.
    friend ostream& operator<<(ostream& os, const Point3D& pt);
};