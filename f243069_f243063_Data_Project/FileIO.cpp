#include "FileIO.h"
#include <fstream>
#include <iostream>
using namespace std;
void FileIO::saveRegistry(HashTable& registry, string filename) {
    ofstream outFile(filename.c_str());
    if (!outFile) {
        cout << "error: unable to create file " << filename << endl;
        cout << "please check write permissions." << endl;
        return;
    }

    Aircraft* flights = new Aircraft[1000];
    int count = 0;
    registry.getAllFlights(flights, count);

    if (count == 0) {
        cout << "warning: no flights in registry to save." << endl;
        outFile << 0 << endl;
        outFile.close();
        delete[] flights;
        return;
    }

    outFile << count << endl;

    for (int i = 0; i < count; i++) {
        outFile << flights[i].flightID << endl;
        outFile << flights[i].model << endl;
        outFile << flights[i].fuelLevel << endl;
        outFile << flights[i].origin << endl;
        outFile << flights[i].destination << endl;
        outFile << flights[i].status << endl;
        outFile << flights[i].priority << endl;
        outFile << flights[i].x << endl;
        outFile << flights[i].y << endl;
        outFile << flights[i].timestamp << endl;
    }

    outFile.close();
    delete[] flights;

    cout << "registry saved successfully to " << filename << " (" << count << " flights)" << endl;
}

void FileIO::loadRegistry(HashTable& registry, string filename) {
    ifstream inFile(filename.c_str());

    if (!inFile) {
        cout << "error: unable to open file " << filename << endl;
        cout << "file may not exist or is not readable." << endl;
        return;
    }

    int count;
    inFile >> count;

    if (inFile.fail()) {
        cout << "error: corrupted file format!" << endl;
        inFile.close();
        return;
    }

    if (count == 0) {
        cout << "warning: no flights to load from " << filename << endl;
        inFile.close();
        return;
    }

    inFile.ignore();

    int loadedCount = 0;
    for (int i = 0; i < count; i++) {
        Aircraft aircraft;
        getline(inFile, aircraft.flightID);
        getline(inFile, aircraft.model);
        inFile >> aircraft.fuelLevel;
        inFile.ignore();
        getline(inFile, aircraft.origin);
        getline(inFile, aircraft.destination);
        getline(inFile, aircraft.status);
        inFile >> aircraft.priority;
        inFile >> aircraft.x;
        inFile >> aircraft.y;
        inFile >> aircraft.timestamp;
        inFile.ignore();

        if (inFile.fail()) {
            cout << "warning: error reading flight data at entry " << (i + 1) << endl;
            continue;
        }

        registry.insert(aircraft.flightID, aircraft);
        loadedCount++;
    }

    inFile.close();
    cout << "registry loaded successfully from " << filename << " (" << loadedCount << " flights)" << endl;
}

void FileIO::saveLogs(AVLTree& logs, string filename) {
    ofstream outFile(filename.c_str());

    if (!outFile) {
        cout << "error: unable to create file " << filename << endl;
        cout << "please check write permissions." << endl;
        return;
    }

    Aircraft* logArray = new Aircraft[1000];
    int count = 0;
    logs.getAllLogs(logArray, count);

    if (count == 0) {
        cout << "warning: no flight logs to save." << endl;
        outFile << 0 << endl;
        outFile.close();
        delete[] logArray;
        return;
    }

    outFile << count << endl;

    for (int i = 0; i < count; i++) {
        outFile << logArray[i].flightID << endl;
        outFile << logArray[i].model << endl;
        outFile << logArray[i].fuelLevel << endl;
        outFile << logArray[i].origin << endl;
        outFile << logArray[i].destination << endl;
        outFile << logArray[i].status << endl;
        outFile << logArray[i].priority << endl;
        outFile << logArray[i].x << endl;
        outFile << logArray[i].y << endl;
        outFile << logArray[i].timestamp << endl;
    }

    outFile.close();
    delete[] logArray;

    cout << "flight logs saved successfully to " << filename << " (" << count << " logs)" << endl;
}

void FileIO::loadLogs(AVLTree& logs, string filename) {
    ifstream inFile(filename.c_str());

    if (!inFile) {
        cout << "error: unable to open file " << filename << endl;
        cout << "file may not exist or is not readable." << endl;
        return;
    }

    int count;
    inFile >> count;

    if (inFile.fail()) {
        cout << "error: corrupted file format!" << endl;
        inFile.close();
        return;
    }

    if (count == 0) {
        cout << "warning: no logs to load from " << filename << endl;
        inFile.close();
        return;
    }

    inFile.ignore();

    int loadedCount = 0;
    for (int i = 0; i < count; i++) {
        Aircraft aircraft;
        getline(inFile, aircraft.flightID);
        getline(inFile, aircraft.model);
        inFile >> aircraft.fuelLevel;
        inFile.ignore();
        getline(inFile, aircraft.origin);
        getline(inFile, aircraft.destination);
        getline(inFile, aircraft.status);
        inFile >> aircraft.priority;
        inFile >> aircraft.x;
        inFile >> aircraft.y;
        inFile >> aircraft.timestamp;
        inFile.ignore();

        if (inFile.fail()) {
            cout << "warning error reading log data at entry " << (i + 1) << endl;
            continue;
        }

        logs.insertFlight(aircraft);
        loadedCount++;
    }

    inFile.close();
    cout << "flight logs loaded successfully from " << filename << " (" << loadedCount << " logs)" << endl;
}