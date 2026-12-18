#include <iostream>
#include "project.h"

using namespace std;

int currentTime = 0;

int main(){
    initializeRoads();

    cout << "\n========== LOCATION NAME TESTING ==========\n";

    setLocationName(0, "Warehouse");
    setLocationName(1, "Main Market");
    setLocationName(2, "University");
    setLocationName(3, "Hospital");
    setLocationName(4, "Airport");
    setLocationName(5, "Shopping Mall");

    displayRoads();

    cout << "\nLocation 0: " << getLocationName(0) << endl;
    cout << "Location 3: " << getLocationName(3) << endl;

    // Add roads
    addRoad(0, 1, 4);
    addRoad(0, 2, 7);
    addRoad(1, 2, 2);
    addRoad(1, 3, 5);
    addRoad(2, 3, 3);
    addRoad(2, 4, 6);
    addRoad(3, 4, 2);
    addRoad(3, 5, 7);
    addRoad(4, 5, 3);

    // Display network
    displayRoads();

    // Test shortest path
    int path[MAX_LOCATIONS];
    int pathCount = 0;

    int cost = shortestPath(0, 5, path, pathCount);

    cout << "\nShortest Path: ";
    displayPath(path, pathCount);

    cout << "\nTotal Cost: " << cost << endl;

    // TEST 1: Update road cost
    cout << "\n--- UPDATE ROAD ---\n";
    updateRoadCost(0, 1, 10);

    // TEST 2: Increase traffic
    cout << "\n--- INCREASE TRAFFIC ---\n";
    increaseTraffic(1, 2, 5);

    // TEST 3: Block road
    cout << "\n--- BLOCK ROAD ---\n";
    blockRoad(3, 4);

    // TEST 4: Display updated network
    displayRoads();

    // TEST 5: Find shortest path again
    pathCount = 0;

    cost = shortestPath(0, 5, path, pathCount);

    cout << "\nNew Shortest Path: ";

    if (cost == INF){
        cout << "No route available.";
    }

    else{
        displayPath(path, pathCount);
        cout << "\nNew Total Cost: " << cost;
    }

    cout << endl;

    cout << "\n--- INVALID INPUT TESTING ---\n";

    // Invalid location
    addRoad(15, 2, 5);

    // Same starting and ending location
    addRoad(2, 2, 5);

    // Negative cost
    addRoad(1, 4, -5);

    // Update a road that does not exist
    updateRoadCost(0, 5, 10);

    // Block an already blocked road
    blockRoad(3, 4);

    // Traffic on a blocked road
    increaseTraffic(3, 4, 5);

    cout << "\n========== STRATEGY TESTING ==========\n";

    addVehicle(101, 100, 0);

    addPackage(201, 5, 5, 1, 50, 0);
    addPackage(202, 1, 5, 2, 40, 0);
    addPackage(203, 2, 5, 3, 30, 0);

    // Assign packages to vehicle
    Package* p;

    p = findPackage(201);
    p->status = 1;
    p->vehicleID = 101;

    p = findPackage(202);
    p->status = 1;
    p->vehicleID = 101;

    p = findPackage(203);
    p->status = 1;
    p->vehicleID = 101;

    // Compare strategies
    compareStrategies(101);

    cout << "\n========== GET ROAD COST TESTING ==========\n";

    // 1. Existing road
    cout << "Cost of road 0-1: " << getRoadCost(0, 1) << endl;

    // 2. Another existing road
    cout << "Cost of road 2-4: " << getRoadCost(2, 4) << endl;

    // 3. Blocked road
    cout << "Cost of blocked road 3-4: " << getRoadCost(3, 4) << endl;

    // 4. Road that was never added
    cout << "Cost of nonexistent road 0-5: " << getRoadCost(0, 5) << endl;

    // 5. Invalid location
    cout << "Cost of invalid road 15-2: " << getRoadCost(15, 2) << endl;

    return 0;
}