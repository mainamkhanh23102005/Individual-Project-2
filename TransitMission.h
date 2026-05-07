#pragma once
#include "DroneMission.h"
#include "Line3D.h"
#include <iostream>

using namespace std;

// A standard A-to-B flight. Inherits the basic mission stuff.
class TransitMission : public DroneMission {
private:
    Line3D path;
public:
    TransitMission(int id, Line3D p) : DroneMission(id), path(p) {}
    
    void executeMission() override {
        cout << "[TRANSIT " << missionID << "]: Flying along path " << path << "\n";
        status = "Completed";
    }
};