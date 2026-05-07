#pragma once
#include <string>

using namespace std;

class DroneMission {
protected:
    // Why protected and not private? Because if it's private, the child 
    // classes can't see it. Protected means "only my kids get the key."
    int missionID;
    string status;

public:
    DroneMission(int id) : missionID(id), status("Pending") {}
    
    // Virtual destructor is mandatory when you use inheritance, otherwise 
    // deleting a child object through a parent pointer causes massive memory leaks.
    virtual ~DroneMission() {}

    // Pure virtual function (= 0). We are forcing every child class to write 
    // their own execute routine.
    virtual void executeMission() = 0; 
};