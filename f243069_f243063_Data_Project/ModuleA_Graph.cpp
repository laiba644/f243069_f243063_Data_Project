#include "ModuleA_Graph.h"
#include <limits.h>

EdgeNode::EdgeNode(int dest, int w) : destIndex(dest), weight(w), next(nullptr) {}

GraphNode::GraphNode() : name(""), x(0), y(0), adjList(nullptr) {}
GraphNode::GraphNode(string n, int px, int py) : name(n), x(px), y(py), adjList(nullptr) {}

Graph::Graph(int cap) : nodeCount(0), capacity(cap) {
    nodes = new GraphNode[capacity];
}
Graph::~Graph() {
    for (int i = 0; i < nodeCount; i++) {
        EdgeNode* curr = nodes[i].adjList;
        while (curr) {
            EdgeNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
    delete[] nodes;
}
void Graph::resize() {
    int newCapacity = capacity * 2;
    GraphNode* newNodes = new GraphNode[newCapacity];
    for (int i = 0; i < nodeCount; i++) {
        newNodes[i] = nodes[i];
    }
    delete[] nodes;
    nodes = newNodes;
    capacity = newCapacity;
}
int Graph::addNode(string name, int x, int y) {
    if (nodeCount >= capacity) {
        resize();
    }
    nodes[nodeCount] = GraphNode(name, x, y);
    return nodeCount++;
}
void Graph::addEdge(int src, int dest, int weight) {
    if (src >= 0 && src < nodeCount && dest >= 0 && dest < nodeCount) {
        EdgeNode* newEdge = new EdgeNode(dest, weight);
        newEdge->next = nodes[src].adjList;
        nodes[src].adjList = newEdge;
    }
}
int Graph::findNodeIndex(string name) {
    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].name == name) {
            return i;
        }
    }
    return -1;
}
GraphNode Graph::getNode(int index) {
    if (index >= 0 && index < nodeCount) {
        return nodes[index];
    }
    return GraphNode();
}
int Graph::getNodeCount() {
    return nodeCount;
}
void Graph::dijkstra(int srcIndex, int* dist, int* prev) {
    bool* visited = new bool[nodeCount];
    for (int i = 0; i < nodeCount; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
        visited[i] = false;
    }
    dist[srcIndex] = 0;
    for (int count = 0; count < nodeCount - 1; count++) {
        int minDist = INT_MAX;
        int u = -1;
        for (int i = 0; i < nodeCount; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }
        if (u == -1)
            break;
        visited[u] = true;
        EdgeNode* edge = nodes[u].adjList;
        while (edge) {
            int v = edge->destIndex;
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + edge->weight < dist[v]) {
                dist[v] = dist[u] + edge->weight;
                prev[v] = u;
            }
            edge = edge->next;
        }
    }
    delete[] visited;
}
void Graph::printPath(int* prev, int dest, string* path, int& pathLen) {
    if (prev[dest] == -1) {
        path[pathLen++] = nodes[dest].name;
        return;
    }
    printPath(prev, prev[dest], path, pathLen);
    path[pathLen++] = nodes[dest].name;
}

Radar::Radar(int s) : size(s) {
    grid = new char* [size];
    for (int i = 0; i < size; i++) {
        grid[i] = new char[size];
        for (int j = 0; j < size; j++) {
            grid[i][j] = '.';
        }
    }
}
Radar::~Radar() {
    for (int i = 0; i < size; i++) {
        delete[] grid[i];
    }
    delete[] grid;
}
void Radar::clear() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == 'P') {
                grid[i][j] = '.';
            }
        }
    }
}
void Radar::setAirport(int x, int y) {
    if (x >= 0 && x < size && y >= 0 && y < size) {
        grid[x][y] = 'A';
    }
}
void Radar::setPlane(int x, int y) {
    if (x >= 0 && x < size && y >= 0 && y < size) {
        grid[x][y] = 'P';
    }
}

bool Radar::isOccupied(int x, int y) {
    if (x >= 0 && x < size && y >= 0 && y < size) {
        return grid[x][y] == 'P';
    }
    return false;
}
void Radar::display() {
    cout << "   RADAR DISPLAY    " << endl;
    cout << "  ";
    for (int i = 0; i < size; i++) {
        if (i < 10) 
            cout << " " << i;
        else
            cout << i;
    }
    cout << endl;
    for (int i = 0; i < size; i++) {
        if (i < 10)
            cout << " " << i;
        else
            cout << i;
        for (int j = 0; j < size; j++) {
            cout << " " << grid[i][j];
        }
        cout << endl;
    }
    cout << "legend: A=airport, P=plane, .=empty" << endl;
}
int Radar::getSize() {
    return size;
}