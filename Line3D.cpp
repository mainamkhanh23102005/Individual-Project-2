#include "Line3D.h"
#include <cmath>

using namespace std;

// Gotta initialize static stuff outside the class, otherwise the linker freaks out.
int Line3D::activeLinesCount = 0;

Line3D::Line3D() {
    startPoint = new Point3D();
    endPoint = new Point3D();
    activeLinesCount++;
}

Line3D::Line3D(const Point3D& start, const Point3D& end) {
    startPoint = new Point3D(start.getX(), start.getY(), start.getZ());
    endPoint = new Point3D(end.getX(), end.getY(), end.getZ());
    activeLinesCount++;
}

// THE RULE OF THREE: Copy Constructor
Line3D::Line3D(const Line3D& other) {
    // Deep copy! We want entirely new memory addresses, not just pointing 
    // to the same data as the old line.
    startPoint = new Point3D(*other.startPoint);
    endPoint = new Point3D(*other.endPoint);
    activeLinesCount++;
}

// THE RULE OF THREE: Destructor
Line3D::~Line3D() {
    // Cleanup time. If we don't delete our pointers, our RAM slowly fills up and crashes.
    delete startPoint;
    delete endPoint;
    activeLinesCount--;
}

// THE RULE OF THREE: Assignment Operator
Line3D& Line3D::operator=(const Line3D& other) {
    // Check for self-assignment (making sure we aren't doing A = A)
    if (this != &other) {
        *this->startPoint = *other.startPoint;
        *this->endPoint = *other.endPoint;
    }
    return *this;
}

Point3D Line3D::getStart() const { return *startPoint; }
Point3D Line3D::getEnd() const { return *endPoint; }

Line3D::operator double() const {
    double dx = endPoint->getX() - startPoint->getX();
    double dy = endPoint->getY() - startPoint->getY();
    double dz = endPoint->getZ() - startPoint->getZ();
    return sqrt(dx*dx + dy*dy + dz*dz);
}

int Line3D::getActiveLinesCount() { return activeLinesCount; }

ostream& operator<<(ostream& os, const Line3D& line) {
    os << "[" << *(line.startPoint) << " -> " << *(line.endPoint) << "]";
    return os;
}