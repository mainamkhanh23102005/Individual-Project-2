#include "Point3D.h"

using namespace std;

Point3D::Point3D() : x(0.0), y(0.0), z(0.0) {}
Point3D::Point3D(double x, double y, double z) : x(x), y(y), z(z) {}

double Point3D::getX() const { return x; }
double Point3D::getY() const { return y; }
double Point3D::getZ() const { return z; }

void Point3D::setCoordinates(double x, double y, double z) {
    // using 'this->' so the compiler knows which 'x' is the class variable 
    // and which 'x' is the parameter we just passed in.
    this->x = x; 
    this->y = y; 
    this->z = z;
}

bool Point3D::operator==(const Point3D& other) const {
    return (x == other.x && y == other.y && z == other.z);
}

ostream& operator<<(ostream& os, const Point3D& pt) {
    os << "(" << pt.x << ", " << pt.y << ", " << pt.z << ")";
    return os;
}