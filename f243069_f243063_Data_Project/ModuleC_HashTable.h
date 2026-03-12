#ifndef MODULE_C_HASHTABLE_H
#define MODULE_C_HASHTABLE_H

#include "Aircraft.h"

struct HashNode {
    string key;
    Aircraft data;
    HashNode* next;

    HashNode(string k, Aircraft d);
};

class HashTable {
private:
    HashNode** table;
    int tableSize;
    int count;

    int hashFunction(string key);

public:
    HashTable(int size = 50);
    ~HashTable();

    void insert(string flightID, Aircraft aircraft);
    Aircraft* search(string flightID);
    bool update(string flightID, Aircraft newData);
    bool remove(string flightID);
    void displayAll();
    void displayFlight(string flightID);
    int getCount();
    void getAllFlights(Aircraft* arr, int& size);
};

#endif