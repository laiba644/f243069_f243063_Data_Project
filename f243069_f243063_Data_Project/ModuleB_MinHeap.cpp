#include "ModuleB_MinHeap.h"
#include <iostream>
using namespace std;

MinHeap::MinHeap(int cap) : capacity(cap), heapSize(0) {
    heap = new Aircraft[capacity];
}

MinHeap::~MinHeap() {
    delete[] heap;
}

void MinHeap::resize() {
    int newCapacity = capacity * 2;
    Aircraft* newHeap = new Aircraft[newCapacity];
    for (int i = 0; i < heapSize; i++) {
        newHeap[i] = heap[i];
    }
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

int MinHeap::parent(int i) {
    return (i - 1) / 2;
}

int MinHeap::leftChild(int i) {
    return 2 * i + 1;
}

int MinHeap::rightChild(int i) {
    return 2 * i + 2;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0 && heap[parent(index)].priority > heap[index].priority) {
        Aircraft temp = heap[index];
        heap[index] = heap[parent(index)];
        heap[parent(index)] = temp;
        index = parent(index);
    }
}

void MinHeap::heapifyDown(int index) {
    int smallest = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < heapSize && heap[left].priority < heap[smallest].priority) {
        smallest = left;
    }
    if (right < heapSize && heap[right].priority < heap[smallest].priority) {
        smallest = right;
    }

    if (smallest != index) {
        Aircraft temp = heap[index];
        heap[index] = heap[smallest];
        heap[smallest] = temp;
        heapifyDown(smallest);
    }
}

void MinHeap::insert(Aircraft aircraft) {
    if (heapSize >= capacity) {
        resize();
    }

    heap[heapSize] = aircraft;
    heapifyUp(heapSize);
    heapSize++;

    cout << "flight " << aircraft.flightID << " added to landing queue with priority "
        << aircraft.priority << endl;
}

Aircraft MinHeap::extractMin() {
    if (heapSize <= 0) {
        cout << "landing queue is empty!" << endl;
        return Aircraft();
    }

    Aircraft minAircraft = heap[0];
    heap[0] = heap[heapSize - 1];
    heapSize--;
    heapifyDown(0);

    return minAircraft;
}

Aircraft MinHeap::peek() {
    if (heapSize > 0) {
        return heap[0];
    }
    return Aircraft();
}

bool MinHeap::isEmpty() {
    return heapSize == 0;
}

bool MinHeap::decreaseKey(string flightID, int newPriority) {
    int index = -1;
    for (int i = 0; i < heapSize; i++) {
        if (heap[i].flightID == flightID) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "flight not found in landing queue!" << endl;
        return false;
    }

    if (newPriority >= heap[index].priority) {
        cout << "new priority must be higher (lower number)!" << endl;
        return false;
    }

    heap[index].priority = newPriority;
    heapifyUp(index);

    cout << "priority updated for flight " << flightID << " to " << newPriority << endl;
    return true;
}

void MinHeap::display() {
    if (heapSize == 0) {
        cout << "landing queue is empty." << endl;
        return;
    }

    cout << "   landing queue   " << endl;
    for (int i = 0; i < heapSize; i++) {
        cout << (i + 1) << ". " << heap[i].flightID
            << " | priority: " << heap[i].priority;

        if (heap[i].priority == 1) 
            cout << " (CRITICAL)";
        else if (heap[i].priority == 2)
            cout << " (HIGH)";
        else if (heap[i].priority == 3)
            cout << " (MEDIUM)";
        else 
            cout << " (LOW)";

        cout << " | fuel: " << heap[i].fuelLevel << " % " << endl;
    }
}

int MinHeap::getSize() {
    return heapSize;
}