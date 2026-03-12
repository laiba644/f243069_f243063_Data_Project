#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <string>
using namespace std;

struct Aircraft {
    string flightID;
    string model;
    int fuelLevel;
    string origin;
    string destination;
    string status;
    int priority;
    int x, y;
    long long timestamp;

    Aircraft();
    Aircraft(string id, string m, int fuel, string orig, string dest,
        string stat, int prior, int px, int py);
};

#endif