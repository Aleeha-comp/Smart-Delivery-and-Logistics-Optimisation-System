#include <iostream>
#include <iomanip>
#include "project.h"

using namespace std;

// Define global simulation time only once
int currentTime = 0;

int deliveredCount = 0;
int delayedCount = 0;
int totalTravelCost = 0;


// Display test result
void showResult(string testName, bool passed){

    cout << "\n[" << (passed ? "PASS" : "FAIL") << "] "
         << testName << endl;
}


// Display shortest path result
void testShortestPath(int start, int finish){

    int path[MAX_LOCATIONS];
    int count = 0;

    int cost = shortestPath(start, finish, path, count);

    if (cost == INF){
        cout << "No route available.\n";
    }
    else{
        cout << "Route: ";
        displayPath(path, count);
        cout << "\nTotal Effective Cost: " << cost << endl;
    }
}


int main(){

    cout << "\n========================================";
    cout << "\n MEMBER 2 - COMPLETE MODULE TESTING";
    cout << "\n========================================\n";

    // =====================================
    // TEST 1: INITIALIZATION AND LOCATIONS
    // =====================================

    cout << "\n========== TEST 1: INITIALIZATION ==========\n";

    initializeRoads();

    setLocationName(0, "Warehouse");
    setLocationName(1, "Main Market");
    setLocationName(2, "University");
    setLocationName(3, "Hospital");
    setLocationName(4, "Airport");
    setLocationName(5, "Shopping Mall");

    cout << "\nLocation Names:\n";

    for (int i = 0; i < 6; i++){
        cout << i << " = " << getLocationName(i) << endl;
    }

    showResult("Location initialization",
               getLocationName(0) == "Warehouse");

    // =====================================
    // TEST 2: ROAD ADDITION
    // =====================================

    cout << "\n========== TEST 2: ROAD ADDITION ==========\n";

    addRoad(0, 1, 4);
    addRoad(0, 2, 7);
    addRoad(1, 2, 2);
    addRoad(1, 3, 5);
    addRoad(2, 3, 3);
    addRoad(2, 4, 6);
    addRoad(3, 4, 2);
    addRoad(3, 5, 7);
    addRoad(4, 5, 3);

    displayRoads();

    showResult("Road addition",
               getRoadCost(0, 1) == 4);

    cout << "\nDuplicate Road Test:\n";
    showResult("Duplicate road rejected",
               !addRoad(0, 1, 8));

    cout << "\nInvalid Road Tests:\n";

    showResult("Invalid location rejected",
               !addRoad(15, 2, 5));

    showResult("Same location rejected",
               !addRoad(2, 2, 5));

    showResult("Negative cost rejected",
               !addRoad(1, 4, -5));

    // =====================================
    // TEST 3: ROAD COST UPDATE
    // =====================================

    cout << "\n========== TEST 3: ROAD COST UPDATE ==========\n";

    updateRoadCost(0, 1, 10);

    cout << "Updated cost 0-1: "
         << getRoadCost(0, 1) << endl;

    showResult("Road cost updated",
               getRoadCost(0, 1) == 10);

    // =====================================
    // TEST 4: MANUAL TRAFFIC
    // =====================================

    cout << "\n========== TEST 4: MANUAL TRAFFIC ==========\n";

    setTrafficCondition(0, 1, LOW_TRAFFIC);
    setTrafficCondition(0, 2, MEDIUM_TRAFFIC);
    setTrafficCondition(1, 2, HIGH_TRAFFIC);

    cout << "\nTraffic Conditions:\n";

    cout << "Warehouse-Main Market: "
         << getTrafficCondition(0, 1) << endl;

    cout << "Warehouse-University: "
         << getTrafficCondition(0, 2) << endl;

    cout << "Main Market-University: "
         << getTrafficCondition(1, 2) << endl;

    showResult("Low traffic cost",
               getEffectiveRoadCost(0, 1) == 10);

    showResult("Medium traffic cost",
               getEffectiveRoadCost(0, 2) == 10);

    showResult("High traffic cost",
               getEffectiveRoadCost(1, 2) == 9);

    // =====================================
    // TEST 5: DIJKSTRA
    // =====================================

    cout << "\n========== TEST 5: DIJKSTRA ==========\n";

    testShortestPath(0, 5);

    int path[MAX_LOCATIONS];
    int count = 0;

    int shortestCost = shortestPath(0, 5, path, count);

    showResult("Shortest path found",
               shortestCost != INF);

    showResult("Path starts at Warehouse",
               count > 0 && path[0] == 0);

    showResult("Path ends at Shopping Mall",
               count > 0 && path[count - 1] == 5);

    // =====================================
    // TEST 6: BLOCK ROAD
    // =====================================

    cout << "\n========== TEST 6: ROAD BLOCKING ==========\n";

    blockRoad(3, 4);

    showResult("Road blocked",
               getRoadCost(3, 4) == INF);

    cout << "\nShortest path after blockage:\n";
    testShortestPath(0, 5);

    showResult("Alternative path remains available",
               shortestPath(0, 5, path, count) != INF);

    // =====================================
    // TEST 7: ALTERNATIVE ROUTE
    // =====================================

    cout << "\n========== TEST 7: ALTERNATIVE ROUTE ==========\n";

    findAlternativeRoute(0, 5);

    // =====================================
    // TEST 8: ROAD REOPENING
    // =====================================

    cout << "\n========== TEST 8: ROAD REOPENING ==========\n";

    reopenRoad(3, 4);

    showResult("Road reopened",
               getRoadCost(3, 4) == 2);

    cout << "\nRestored shortest path:\n";
    testShortestPath(0, 5);

    // =====================================
    // TEST 9: TRAFFIC-BASED ROUTING
    // =====================================

    cout << "\n========== TEST 9: TRAFFIC-BASED ROUTING ==========\n";

    setTrafficCondition(0, 1, HIGH_TRAFFIC);
    setTrafficCondition(0, 2, LOW_TRAFFIC);
    setTrafficCondition(1, 2, HIGH_TRAFFIC);

    cout << "\nUpdated Road Network:\n";
    displayRoads();

    cout << "\nNew shortest path:\n";
    testShortestPath(0, 5);

    // =====================================
    // TEST 10: MULTIPLE DESTINATION STRATEGY
    // =====================================

    cout << "\n========== TEST 10: MULTIPLE DESTINATIONS ==========\n";

    addVehicle(101, 100, 0);

    addPackage(201, 5, 5, 1, 50, 0);
    addPackage(202, 1, 5, 2, 40, 0);
    addPackage(203, 2, 5, 3, 30, 0);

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

    compareStrategies(101);

    // =====================================
    // TEST 11: ROUTE ANALYTICS
    // =====================================

    cout << "\n========== TEST 11: ROUTE ANALYTICS ==========\n";

    analyzeRoute(0, 5);

    // =====================================
    // TEST 12: AUTOMATIC TRAFFIC
    // =====================================

    cout << "\n========== TEST 12: AUTOMATIC TRAFFIC ==========\n";

    // Time interval 0-10: LOW

    currentTime = 5;

    cout << "\n--- SIMULATION TIME: 5 ---\n";

    updateTrafficByTime();

    showResult("Low traffic interval",
               getTrafficCondition(0, 1) == LOW_TRAFFIC);

    // Time interval 11-20: MEDIUM

    currentTime = 15;

    cout << "\n--- SIMULATION TIME: 15 ---\n";

    updateTrafficByTime();

    showResult("Medium traffic interval",
               getTrafficCondition(0, 1) == MEDIUM_TRAFFIC);

    // Time interval 21-30: HIGH

    currentTime = 25;

    cout << "\n--- SIMULATION TIME: 25 ---\n";

    updateTrafficByTime();

    showResult("High traffic interval",
               getTrafficCondition(0, 1) == HIGH_TRAFFIC);

    // Time 31 onwards: LOW

    currentTime = 35;

    cout << "\n--- SIMULATION TIME: 35 ---\n";

    updateTrafficByTime();

    showResult("Traffic returns to low",
               getTrafficCondition(0, 1) == LOW_TRAFFIC);

    // =====================================
    // TEST 13: UNREACHABLE DESTINATION
    // =====================================

    cout << "\n========== TEST 13: UNREACHABLE DESTINATION ==========\n";

    // Block every road connected to Shopping Mall

    blockRoad(3, 5);
    blockRoad(4, 5);

    int unreachableCost = shortestPath(0, 5, path, count);

    cout << "\nAttempting route to Shopping Mall:\n";
    testShortestPath(0, 5);

    showResult("Unreachable destination detected",
               unreachableCost == INF);

    cout << "\nAlternative route when destination is isolated:\n";
    findAlternativeRoute(0, 5);

    // =====================================
    // TEST 14: INVALID LOCATION TESTS
    // =====================================

    cout << "\n========== TEST 14: INVALID INPUTS ==========\n";

    showResult("Invalid shortest path rejected",
               shortestPath(15, 5, path, count) == INF);

    showResult("Invalid traffic location rejected",
               !setTrafficCondition(15, 2, HIGH_TRAFFIC));

    showResult("Invalid road cost query",
               getRoadCost(15, 2) == INF);

    // =====================================
    // FINAL SUMMARY
    // =====================================

    cout << "\n========================================";
    cout << "\n MEMBER 2 TESTING COMPLETED";
    cout << "\n========================================\n";

    return 0;
}
