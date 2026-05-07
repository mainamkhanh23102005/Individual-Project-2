#include <iostream>
#include <limits>
#include "Point3D.h"
#include "Line3D.h"
#include "SwarmManager.h"
#include "BlackBoxLogger.h"

using namespace std;

// Users are terrible at typing numbers. This helper function traps them in a loop
// if they try to type letters, so the program doesn't explode.
Point3D getCoords(string prompt) {
    double x, y, z;
    cout << prompt;
    while (!(cin >> x >> y >> z)) {
        cin.clear(); // turn off the error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush the garbage out
        cout << "Error: Enter exactly 3 numbers (x y z): ";
    }
    return Point3D(x, y, z);
}

int main() {
    BlackBoxLogger::logEvent("System Boot: Swarm Terminal Online.");
    cout << "=== ADVANCED SWARM TRAJECTORY CALCULATOR ===\n\n";

    int numDrones;
    cout << "How many drones are in the swarm? ";
    while (!(cin >> numDrones) || numDrones < 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Please enter a number of 2 or higher: ";
    }

    BlackBoxLogger::logEvent("Allocating dynamic array for " + to_string(numDrones) + " drones.");
    
    // CREATE THE ARRAY: This passes the number to the constructor, 
    // which triggers 'new Line3D[numDrones]' behind the scenes!
    SwarmManager swarm(numDrones);

    // Loop to get coordinates and fill the array slots
    for (int i = 0; i < numDrones; i++) {
        cout << "\n--- Input Data for Drone " << i + 1 << " ---\n";
        Point3D start = getCoords("Enter Start Coordinates (x y z): ");
        Point3D end = getCoords("Enter End Coordinates (x y z): ");
        
        // Slot the drone directly into the array at index 'i'
        swarm.setDronePath(i, Line3D(start, end));
    }

    BlackBoxLogger::logEvent("Commencing Swarm Math Analysis.");
    
    // Run the massive math calculations
    swarm.analyzeSwarm();
    
    BlackBoxLogger::logEvent("Analysis Complete. Memory array flagged for deletion.");

    return 0;
}