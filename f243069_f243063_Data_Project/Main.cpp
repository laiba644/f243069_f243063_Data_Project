#include <iostream>
#include <cstdlib>
#include "Aircraft.h"
#include "ModuleA_Graph.h"
#include "ModuleB_MinHeap.h"
#include "ModuleC_HashTable.h"
#include "ModuleD_AVLTree.h"
#include "FileIO.h"
using namespace std;
long long globalTimestamp = 1;
long long getCurrentTimestamp() {
    return globalTimestamp++;
}
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void initializeAirspace(Graph& graph, Radar& radar) {
   
    int jfk = graph.addNode("JFK", 2, 18);      // top-left
    int lhr = graph.addNode("LHR", 18, 2);      // bottom-right
    int dxb = graph.addNode("DXB", 10, 10);     // center
    int sin = graph.addNode("SIN", 15, 5);      // bottom area

    int wp1 = graph.addNode("WP1", 5, 12);      // left-center
    int wp2 = graph.addNode("WP2", 8, 4);       // lower-left
    int wp3 = graph.addNode("WP3", 15, 15);     // upper-right
    int wp4 = graph.addNode("WP4", 12, 8);      // center-right

    graph.addEdge(jfk, wp1, 50);
    graph.addEdge(wp1, wp4, 60);
    graph.addEdge(wp1, dxb, 80);
    graph.addEdge(wp4, dxb, 30);
    graph.addEdge(wp4, sin, 45);
    graph.addEdge(dxb, wp3, 55);
    graph.addEdge(wp3, lhr, 65);
    graph.addEdge(sin, wp3, 70);
    graph.addEdge(wp2, lhr, 75);
    graph.addEdge(jfk, wp2, 90);
    graph.addEdge(wp2, sin, 40);
    graph.addEdge(dxb, lhr, 95);

  
    radar.setAirport(2, 18);   // JFK
    radar.setAirport(18, 2);   // LHR
    radar.setAirport(10, 10);  // DXB
    radar.setAirport(15, 5);   // SIN
}

void displayMainMenu() {
    cout << endl;
    cout << "                                            " << endl;
    cout << "       SKYNET AIR TRAFFIC CONTROL          " << endl;
    cout << "Developed By Laiba Kashif and Hamna Maryam" << endl;
    cout << "1. AIRSPACE VISUALIZER" << endl;
    cout << "   - display radar grid" << endl;
    cout << "   - show next plane to land" << endl;
    cout << endl;
    cout << "2. FLIGHT CONTROL" << endl;
    cout << "   21. add flight" << endl;
    cout << "   22. declare emergency" << endl;
    cout << "   23. land flight" << endl;
    cout << endl;
    cout << "3. SEARCH & REPORTING" << endl;
    cout << "   31. search flight by id" << endl;
    cout << "   32. print flight log" << endl;
    cout << "   33. find safe route (dijkstra)" << endl;
    cout << endl;
    cout << "4. SYSTEM" << endl;
    cout << "   41. save system state" << endl;
    cout << "   42. load system state" << endl;
    cout << endl;
    cout << "5. display all aircraft registry" << endl;
    cout << "6. display landing queue" << endl;
    cout << "0. exit" << endl;
    cout << "                                   " << endl;
    cout << "enter choice: ";
}

void addNewFlight(Graph& graph, Radar& radar, HashTable& registry, MinHeap& landingQueue) {
    cout << endl << "   add new flight    " << endl;

    string flightID, model, origin, destination;
    int fuelLevel, priority, x, y;

    cout << "enter flight id (e.g., PK-786): ";
    cin >> flightID;
    cin.ignore();

    if (registry.search(flightID) != nullptr) {
        cout << "error flight id already exists! please use a different id." << endl;
        return;
    }

    cout << "enter aircraft model: ";
    getline(cin, model);

    if (model.empty()) {
        cout << "error aircraft model cannot be empty!" << endl;
        return;
    }

    cout << "enter fuel level (0-100): ";
    if (!(cin >> fuelLevel)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "error: invalid fuel level! must be a number." << endl;
        return;
    }

    if (fuelLevel < 0 || fuelLevel > 100) {
        cout << "error: fuel level must be between 0 and 100!" << endl;
        return;
    }

    cout << "enter origin airport: ";
    cin >> origin;

    if (origin.empty()) {
        cout << "error: origin cannot be empty!" << endl;
        return;
    }

    cout << "enter destination airport: ";
    cin >> destination;

    if (destination.empty()) {
        cout << "error: destination cannot be empty!" << endl;
        return;
    }

    cout << "enter priority (1=critical, 2=high, 3=medium, 4=low): ";
    if (!(cin >> priority)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "error: invalid priority! must be a number." << endl;
        return;
    }

    if (priority < 1 || priority > 4) {
        cout << "error: priority must be between 1 and 4!" << endl;
        return;
    }

    cout << "enter starting position x (0-19): ";
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "error: invalid x coordinate! must be a number." << endl;
        return;
    }

    cout << "enter starting position y (0-19): ";
    if (!(cin >> y)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "error: invalid y coordinate! must be a number." << endl;
        return;
    }

    if (x < 0 || x >= radar.getSize() || y < 0 || y >= radar.getSize()) {
        cout << "error: coordinates must be between 0 and " << (radar.getSize() - 1) << "!" << endl;
        return;
    }

    
    if (radar.isOccupied(x, y)) {
        cout << "error: position occupied! collision detected." << endl;
        return;
    }

    Aircraft aircraft(flightID, model, fuelLevel, origin, destination, "in flight", priority, x, y);

    registry.insert(flightID, aircraft);

    landingQueue.insert(aircraft);

    radar.setPlane(x, y);

    cout << "flight added successfully!" << endl;
}

void declareEmergency(HashTable& registry, MinHeap& landingQueue) {
    cout << endl << "declare emergency" << endl;

    string flightID;
    cout << "enter flight id: ";
    cin >> flightID;

    if (flightID.empty()) {
        cout << "error: flight id cannot be empty!" << endl;
        return;
    }

    Aircraft* aircraft = registry.search(flightID);
    if (aircraft == nullptr) {
        cout << "flight not found!" << endl;
        return;
    }

    cout << "emergency types:" << endl;
    cout << "1. medical emergency" << endl;
    cout << "2. engine failure" << endl;
    cout << "3. hijack" << endl;
    cout << "4. low fuel" << endl;
    cout << "enter emergency type: ";

    int emergencyType;
    if (!(cin >> emergencyType)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "error: invalid emergency type! must be a number." << endl;
        return;
    }

    if (emergencyType < 1 || emergencyType > 4) {
        cout << "error: emergency type must be between 1 and 4!" << endl;
        return;
    }

    int newPriority = 1;
    if (emergencyType == 4) {
        newPriority = 2;
        aircraft->status = "low fuel emergency";
    }
    else {
        aircraft->status = "critical emergency";
    }

    aircraft->priority = newPriority;
    registry.update(flightID, *aircraft);
    landingQueue.decreaseKey(flightID, newPriority);

    cout << "emergency declared for flight " << flightID << endl;
}

void processLanding(Radar& radar, HashTable& registry, MinHeap& landingQueue, AVLTree& flightLog) {
    cout << endl << "=== process landing ===" << endl;

    if (landingQueue.isEmpty()) {
        cout << "no flights in landing queue!" << endl;
        return;
    }

    Aircraft landedFlight = landingQueue.extractMin();

    cout << "landing flight: " << landedFlight.flightID << endl;

   
    landedFlight.status = "landed";
    landedFlight.timestamp = getCurrentTimestamp();

    radar.clear();

  
    flightLog.insertFlight(landedFlight);

   
    registry.remove(landedFlight.flightID);

    cout << "flight " << landedFlight.flightID << " has landed successfully!" << endl;
}

void searchFlight(HashTable& registry) {
    cout << endl << "search flight " << endl;

    string flightID;
    cout << "enter flight id: ";
    cin >> flightID;

    if (flightID.empty()) {
        cout << "error: flight id cannot be empty!" << endl;
        return;
    }

    registry.displayFlight(flightID);
}

void findSafeRoute(Graph& graph) {
    cout << endl << " find safe route (dijkstra's algorithm) " << endl;

    string currentLocation, targetAirport;
    cout << "enter current location (node name): ";
    cin >> currentLocation;

    if (currentLocation.empty()) {
        cout << "error current location cannot be empty!" << endl;
        return;
    }

    cout << "enter nearest airport to route to: ";
    cin >> targetAirport;

    if (targetAirport.empty()) {
        cout << "error target airport cannot be empty!" << endl;
        return;
    }

    int srcIndex = graph.findNodeIndex(currentLocation);
    int destIndex = graph.findNodeIndex(targetAirport);

    if (srcIndex == -1) {
        cout << "error current location '" << currentLocation << "' not found!" << endl;
        cout << "available nodes: JFK, LHR, DXB, SIN, WP1, WP2, WP3, WP4" << endl;
        return;
    }

    if (destIndex == -1) {
        cout << "error target airport '" << targetAirport << "' not found!" << endl;
        cout << "available nodes: JFK, LHR, DXB, SIN, WP1, WP2, WP3, WP4" << endl;
        return;
    }

    if (srcIndex == destIndex) {
        cout << "error: source and destination cannot be the same!" << endl;
        return;
    }

    int nodeCount = graph.getNodeCount();
    int* dist = new int[nodeCount];
    int* prev = new int[nodeCount];

    graph.dijkstra(srcIndex, dist, prev);

    if (dist[destIndex] == INT_MAX) {
        cout << "no route found between " << currentLocation << " and " << targetAirport << "!" << endl;
    }
    else {
        cout << "shortest route found!" << endl;
        cout << "total distance: " << dist[destIndex] << " km" << endl;
        cout << "path: ";

        string* path = new string[nodeCount];
        int pathLen = 0;
        graph.printPath(prev, destIndex, path, pathLen);

        for (int i = 0; i < pathLen; i++) {
            cout << path[i];
            if (i < pathLen - 1) cout << " -> ";
        }
        cout << endl;

        delete[] path;
    }

    delete[] dist;
    delete[] prev;
}

void displayAirspaceVisualizer(Radar& radar, MinHeap& landingQueue) {
    cout << endl;
    radar.display();
    cout << endl;

    if (!landingQueue.isEmpty()) {
        Aircraft nextToLand = landingQueue.peek();
        cout << "next to land: " << nextToLand.flightID
            << " (priority: " << nextToLand.priority << ")" << endl;
    }
    else {
        cout << "no flights in landing queue." << endl;
    }
}

int main() {
  
    Graph airspace(50);
    Radar radar(20);
    MinHeap landingQueue(100);
    HashTable registry(50);
    AVLTree flightLog;

    initializeAirspace(airspace, radar);

    cout << "skynet atc simulator initialized successfully!" << endl;
    cout << "airspace configured with 4 airports and 4 waypoints." << endl;

    int choice;
    bool running = true;

    while (running) {
        try {
            displayMainMenu();
            cin >> choice;

      
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "error: invalid input! please enter a valid number." << endl;
                cout << endl << "press enter to continue...";
                cin.get();
                continue;
            }

            switch (choice) {
            case 1:
                clearScreen();
                displayAirspaceVisualizer(radar, landingQueue);
                break;

            case 21:
                addNewFlight(airspace, radar, registry, landingQueue);
                break;

            case 22:
                declareEmergency(registry, landingQueue);
                break;

            case 23:
                processLanding(radar, registry, landingQueue, flightLog);
                break;

            case 31:
                searchFlight(registry);
                break;

            case 32:
                cout << endl;
                flightLog.printLog();
                break;

            case 33:
                findSafeRoute(airspace);
                break;

            case 41:
                FileIO::saveRegistry(registry, "registry.txt");
                FileIO::saveLogs(flightLog, "logs.txt");
                break;

            case 42:
                FileIO::loadRegistry(registry, "registry.txt");
                FileIO::loadLogs(flightLog, "logs.txt");
                break;

            case 5:
                cout << endl;
                registry.displayAll();
                break;

            case 6:
                cout << endl;
                landingQueue.display();
                break;

            case 0:
                cout << endl << "shutting down skynet atc..." << endl;
                cout << "thank you for using skynet!" << endl;
                running = false;
                break;

            default:
                cout << "invalid choice! please select from the menu options." << endl;
            }

            if (running && choice != 1) {
                cout << endl << "press enter to continue...";
                cin.ignore();
                cin.get();
            }
        }
        catch (...) {
            cout << endl << "error: an unexpected error occurred!" << endl;
            cout << "press enter to continue";
            cin.clear();
            cin.ignore(10000, '\n');
            cin.get();
        }
    }

    return system("pause");
}