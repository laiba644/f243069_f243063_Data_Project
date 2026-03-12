#ifndef MODULE_B_MINHEAP_H
#define MODULE_B_MINHEAP_H

#include "Aircraft.h"

class MinHeap {
private:
    Aircraft* heap;
    int capacity;
    int heapSize;

    void resize();
    int parent(int i);
    int leftChild(int i);
    int rightChild(int i);
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MinHeap(int cap = 100);
    ~MinHeap();

    void insert(Aircraft aircraft);
    Aircraft extractMin();
    Aircraft peek();
    bool isEmpty();
    bool decreaseKey(string flightID, int newPriority);
    void display();
    int getSize();
};

#endif