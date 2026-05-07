#pragma once
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

// File I/O. We made the function static so we don't have to actually 
// create a BlackBoxLogger object to use it. Just call it directly.
class BlackBoxLogger {
public:
    static void logEvent(string eventDetails) {
        // ios::app is crucial. It stands for 'append'. It adds new logs to the 
        // bottom of the text file instead of wiping the file clean every time.
        ofstream file("flight_log.txt", ios::app);
        if (file.is_open()) {
            file << "[LOG]: " << eventDetails << "\n";
            file.close();
        } else {
            cerr << "CRITICAL: Could not write to flight_log.txt\n";
        }
    }
};