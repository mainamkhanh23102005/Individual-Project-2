#pragma once
#include "DroneMission.h"
#include "TrajectoryMath.h"
#include "Line3D.h"
#include <iostream>

using namespace std;

// MULTIPLE INHERITANCE! This bad boy grabs mission data from DroneMission 
// AND the collision logic from TrajectoryMath. Best of both worlds.
class EscortMission : public DroneMission, public TrajectoryMath {
private:
    Line3D myPath;
    Line3D vipPath; 

    // Quick helper to grab the dx, dy, dz vectors out of a line
    void getDirectionVector(const Line3D& line, double& dx, double& dy, double& dz) const {
        dx = line.getEnd().getX() - line.getStart().getX();
        dy = line.getEnd().getY() - line.getStart().getY();
        dz = line.getEnd().getZ() - line.getStart().getZ();
    }

public:
    EscortMission(int id, Line3D me, Line3D vip) 
        : DroneMission(id), TrajectoryMath(), myPath(me), vipPath(vip) {}

    // Overriding the math check. Let's make sure we don't crash into the VIP.
    bool isPathSafe() const override {
        double dx1, dy1, dz1, dx2, dy2, dz2;
        getDirectionVector(myPath, dx1, dy1, dz1);
        getDirectionVector(vipPath, dx2, dy2, dz2);

        return isParallel(dx1, dy1, dz1, dx2, dy2, dz2);
    }

    void executeMission() override {
        cout << "[ESCORT " << missionID << "]: Analyzing Flight Equations...\n";
        
        // Flexing the parametric equation math for the professor here
        double dx, dy, dz;
        getDirectionVector(myPath, dx, dy, dz);
        cout << "   -> My Eq: x(t)=" << myPath.getStart().getX() << "+" << dx << "t, y(t)=" 
             << myPath.getStart().getY() << "+" << dy << "t, z(t)=" << myPath.getStart().getZ() << "+" << dz << "t\n";

        if (isPathSafe()) {
            cout << "   -> [MATH SUCCESS]: Trajectories are parallel. No collision detected.\n";
            status = "Executing";
        } else {
            cout << "   -> [MATH WARNING]: Trajectories intersect/skew. CRASH LIKELY!\n";
            status = "Aborted";
        }
    }
};