#pragma once
#include "DroneMission.h"
#include "Point3D.h"
#include <iostream>

using namespace std;

class HoverMission : public DroneMission {
private:
    Point3D hoverPoint;
public:
    HoverMission(int id, Point3D p) : DroneMission(id), hoverPoint(p) {}
    
    void executeMission() override {
        cout << "[HOVER " << missionID << "]: Maintaining position at " << hoverPoint << "\n";
        status = "Completed";
    }
};