#pragma once
#include <iostream>
#include "Line3D.h"
#include "EscortMission.h" 

using namespace std;

class SwarmManager {
private:
    // This pointer will hold our raw dynamic array of drones
    Line3D* activePaths; 
    int totalDrones;

    void getVector(const Line3D& line, double& dx, double& dy, double& dz) const {
        dx = line.getEnd().getX() - line.getStart().getX();
        dy = line.getEnd().getY() - line.getStart().getY();
        dz = line.getEnd().getZ() - line.getStart().getZ();
    }

public:
    // CONSTRUCTOR: Uses the 'new' keyword to dynamically allocate an array
    // in RAM perfectly sized to whatever the user requested.
    SwarmManager(int size) {
        totalDrones = size;
        activePaths = new Line3D[totalDrones]; 
    }

    // DESTRUCTOR: Cleans up the array! We must use 'delete[]' (with brackets) 
    // because we are deleting an entire array, not just one object.
    ~SwarmManager() {
        delete[] activePaths;
    }

    // Inserts a drone into a specific slot in our array
    void setDronePath(int index, const Line3D& path) {
        if (index >= 0 && index < totalDrones) {
            activePaths[index] = path;
        }
    }

    void printEquation(int droneID, const Line3D& line) const {
        double dx, dy, dz;
        getVector(line, dx, dy, dz);
        cout << "Drone " << droneID << " Eq: ";
        cout << "x(t)=" << line.getStart().getX() << "+" << dx << "t, ";
        cout << "y(t)=" << line.getStart().getY() << "+" << dy << "t, ";
        cout << "z(t)=" << line.getStart().getZ() << "+" << dz << "t\n";
    }

    // Runs the math on the whole swarm!
    void analyzeSwarm() const {
        cout << "\n============================================\n";
        cout << "      SWARM MATHEMATICAL ANALYSIS           \n";
        cout << "============================================\n";

        for (int i = 0; i < totalDrones; i++) {
            printEquation(i + 1, activePaths[i]);
        }
        cout << "--------------------------------------------\n";

        TrajectoryMath* math = new EscortMission(0, activePaths[0], activePaths[0]);

        // Double for-loop to compare every drone in the array against the others
        for (int i = 0; i < totalDrones; i++) {
            for (int j = i + 1; j < totalDrones; j++) {
                cout << "Analyzing Drone " << (i+1) << " vs Drone " << (j+1) << ":\n";
                
                double dx1, dy1, dz1, dx2, dy2, dz2;
                getVector(activePaths[i], dx1, dy1, dz1);
                getVector(activePaths[j], dx2, dy2, dz2);

                if (math->isParallel(dx1, dy1, dz1, dx2, dy2, dz2)) {
                    cout << "   -> [SAFE] Paths are PARALLEL. No intersection.\n";
                } 
                else if (math->isPerpendicular(dx1, dy1, dz1, dx2, dy2, dz2)) {
                    cout << "   -> [WARNING] Paths cross at a RIGHT ANGLE (90 degrees)!\n";
                } 
                else {
                    cout << "   -> [DANGER] Paths INTERSECT or SKEW! High collision risk!\n";
                }
            }
        }
        delete math; 
    }
};