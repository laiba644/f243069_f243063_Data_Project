#ifndef MODULE_A_GRAPH_H
#define MODULE_A_GRAPH_H
#include <string>
#include <iostream>
using namespace std;
struct EdgeNode {
    int destIndex;
    int weight;
    EdgeNode* next;
    EdgeNode(int dest, int w);
};
struct GraphNode {
    string name;
    int x, y;
    EdgeNode* adjList;
    GraphNode();
    GraphNode(string n, int px, int py);
};
class Graph {
private:
    GraphNode* nodes;
    int nodeCount;
    int capacity;
    void resize();
public:
    Graph(int cap = 50);
    ~Graph();
    int addNode(string name, int x, int y);
    void addEdge(int src, int dest, int weight);
    int findNodeIndex(string name);
    GraphNode getNode(int index);
    int getNodeCount();
    void dijkstra(int srcIndex, int* dist, int* prev);
    void printPath(int* prev, int dest, string* path, int& pathLen);
};
class Radar {
private:
    char** grid;
    int size;
public:
    Radar(int s = 20);
    ~Radar();
    void clear();
    void setAirport(int x, int y);
    void setPlane(int x, int y);
    bool isOccupied(int x, int y);
    void display();
    int getSize();
};
#endif