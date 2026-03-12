#include "ModuleC_HashTable.h"
#include <iostream>
using namespace std;

HashNode::HashNode(string k, Aircraft d) : key(k), data(d), next(nullptr) {}

HashTable::HashTable(int size) : tableSize(size), count(0) {
    table = new HashNode * [tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < tableSize; i++) {
        HashNode* curr = table[i];
        while (curr) {
            HashNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
    delete[] table;
}

int HashTable::hashFunction(string key) {
    int sum = 0;
    for (int i = 0; i < key.length(); i++) {
        sum += (int)key[i];
    }
    return sum % tableSize;
}

void HashTable::insert(string flightID, Aircraft aircraft) {
    int index = hashFunction(flightID);

    HashNode* curr = table[index];
    while (curr) {
        if (curr->key == flightID) {
            curr->data = aircraft;
            cout << "flight " << flightID << " updated in registry." << endl;
            return;
        }
        curr = curr->next;
    }

    HashNode* newNode = new HashNode(flightID, aircraft);
    newNode->next = table[index];
    table[index] = newNode;
    count++;

    cout << "flight " << flightID << " registered successfully." << endl;
}

Aircraft* HashTable::search(string flightID) {
    int index = hashFunction(flightID);
    HashNode* curr = table[index];

    while (curr) {
        if (curr->key == flightID) {
            return &(curr->data);
        }
        curr = curr->next;
    }

    return nullptr;
}

bool HashTable::update(string flightID, Aircraft newData) {
    int index = hashFunction(flightID);
    HashNode* curr = table[index];

    while (curr) {
        if (curr->key == flightID) {
            curr->data = newData;
            return true;
        }
        curr = curr->next;
    }

    return false;
}

bool HashTable::remove(string flightID) {
    int index = hashFunction(flightID);
    HashNode* curr = table[index];
    HashNode* prev = nullptr;

    while (curr) {
        if (curr->key == flightID) {
            if (prev) {
                prev->next = curr->next;
            }
            else {
                table[index] = curr->next;
            }
            delete curr;
            count--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

void HashTable::displayAll() {
    cout << "=== aircraft registry ===" << endl;
    cout << "total aircraft: " << count << endl << endl;

    for (int i = 0; i < tableSize; i++) {
        HashNode* curr = table[i];
        while (curr) {
            cout << "flight id: " << curr->data.flightID << endl;
            cout << "model: " << curr->data.model << endl;
            cout << "fuel: " << curr->data.fuelLevel << "%" << endl;
            cout << "origin: " << curr->data.origin << endl;
            cout << "destination: " << curr->data.destination << endl;
            cout << "status: " << curr->data.status << endl;
            cout << "position: (" << curr->data.x << ", " << curr->data.y << ")" << endl;
            cout << "------------------------" << endl;
            curr = curr->next;
        }
    }
}

void HashTable::displayFlight(string flightID) {
    Aircraft* aircraft = search(flightID);
    if (aircraft) {
        cout << "=== flight details ===" << endl;
        cout << "flight id: " << aircraft->flightID << endl;
        cout << "model: " << aircraft->model << endl;
        cout << "fuel: " << aircraft->fuelLevel << "%" << endl;
        cout << "origin: " << aircraft->origin << endl;
        cout << "destination: " << aircraft->destination << endl;
        cout << "status: " << aircraft->status << endl;
        cout << "priority: " << aircraft->priority << endl;
        cout << "position: (" << aircraft->x << ", " << aircraft->y << ")" << endl;
    }
    else {
        cout << "flight " << flightID << " not found in registry!" << endl;
    }
}

int HashTable::getCount() {
    return count;
}

void HashTable::getAllFlights(Aircraft* arr, int& size) {
    size = 0;
    for (int i = 0; i < tableSize; i++) {
        HashNode* curr = table[i];
        while (curr) {
            arr[size++] = curr->data;
            curr = curr->next;
        }
    }
}