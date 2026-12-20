
#include <iostream>
#include "project.h"

using namespace std;

int currentTime = 0;
int totalTravelCost = 0;
int delayedCount = 0;
int deliveredCount = 0;

extern EventQueue eventQueue;

int main() {

    initializeRoads();

    cout << "\n========== MEMBER 4 TESTING ==========\n";

    // ==========================================
    // 1. LOCATION SETUP
    // ==========================================

    cout << "\n========== LOCATION SETUP ==========\n";

    setLocationName(0, "Warehouse");
    setLocationName(1, "Main Market");
    setLocationName(2, "University");
    setLocationName(3, "Hospital");
    setLocationName(4, "Airport");
    setLocationName(5, "Shopping Mall");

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

    displayRoads();


    // ==========================================
    // 2. EVENT QUEUE TESTING
    // ==========================================

    cout << "\n========== EVENT QUEUE TESTING ==========\n";

    // TEST 1: Add road blockage event

    cout << "\n--- ADD BLOCK ROAD EVENT ---\n";
    enqueueEvent(1, 1, 3, 0);

    // TEST 2: Add traffic event

    cout << "\n--- ADD TRAFFIC EVENT ---\n";
    enqueueEvent(2, 0, 1, 5);

    // TEST 3: Add vehicle breakdown event

    cout << "\n--- ADD BREAKDOWN EVENT ---\n";
    enqueueEvent(3, 101, 0, 0);

    // TEST 4: Add package priority event

    cout << "\n--- ADD PRIORITY EVENT ---\n";
    enqueueEvent(4, 201, 0, 3);

    // TEST 5: Invalid event type

    cout << "\n--- INVALID EVENT TYPE ---\n";
    enqueueEvent(5, 1, 2, 5);

    // TEST 6: Invalid road locations

    cout << "\n--- INVALID EVENT LOCATIONS ---\n";
    enqueueEvent(1, 15, 2, 0);

    // TEST 7: Invalid traffic value

    cout << "\n--- INVALID TRAFFIC VALUE ---\n";
    enqueueEvent(2, 1, 2, -5);


    // ==========================================
    // 3. VEHICLE AND PACKAGE SETUP
    // ==========================================

    cout << "\n========== VEHICLE AND PACKAGE SETUP ==========\n";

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

    Vehicle* v = findVehicle(101);

    if (v != NULL) {
        v->currentLoad = 15;
    }


    // ==========================================
    // 4. DISPLAY ROUTE TESTING
    // ==========================================

    cout << "\n========== DISPLAY ROUTE TESTING ==========\n";

    // TEST 1: Baseline route

    cout << "\n--- BASELINE ROUTE ---\n";
    displayRoute(101, false);

    // TEST 2: Optimized route

    cout << "\n--- OPTIMIZED ROUTE ---\n";
    displayRoute(101, true);

    // TEST 3: Invalid vehicle

    cout << "\n--- INVALID VEHICLE ROUTE ---\n";
    displayRoute(999, false);


    // ==========================================
    // 5. COMPLETE DELIVERIES TESTING
    // ==========================================

    cout << "\n========== COMPLETE DELIVERIES TESTING ==========\n";

    // TEST 1: Complete vehicle deliveries

    cout << "\n--- COMPLETE DELIVERIES ---\n";
    completeDeliveries(101);

    // TEST 2: Check updated vehicle information

    cout << "\n--- UPDATED VEHICLE INFORMATION ---\n";

    v = findVehicle(101);

    if (v != NULL) {
        cout << "Vehicle ID: " << v->id << endl;
        cout << "New Location: " << v->location << endl;
        cout << "Remaining Load: " << v->currentLoad << endl;
    }

    // TEST 3: Check package delivery status

    cout << "\n--- PACKAGE STATUS ---\n";

    p = findPackage(201);
    if (p != NULL)
        cout << "Package 201 Status: " << p->status << endl;

    p = findPackage(202);
    if (p != NULL)
        cout << "Package 202 Status: " << p->status << endl;

    p = findPackage(203);
    if (p != NULL)
        cout << "Package 203 Status: " << p->status << endl;

    // TEST 4: Try completing deliveries again

    cout << "\n--- REPEAT DELIVERY TEST ---\n";
    completeDeliveries(101);


    // ==========================================
    // 6. PROCESS EVENTS TESTING
    // ==========================================

    cout << "\n========== PROCESS EVENTS TESTING ==========\n";

    // Create a new vehicle and pending packages for event testing

    addVehicle(102, 100, 0);

    addPackage(204, 2, 5, 2, 60, 0);
    addPackage(205, 3, 5, 4, 70, 0);

    cout << "\n--- ADD EVENTS TO QUEUE ---\n";

    // Road blockage event

    enqueueEvent(1, 2, 3, 0);

    // Traffic increase event

    enqueueEvent(2, 0, 1, 3);

    // Package priority change event

    enqueueEvent(4, 204, 0, 4);

    // Vehicle breakdown event

    enqueueEvent(3, 102, 0, 0);

    // Process all queued events

    cout << "\n--- PROCESS QUEUED EVENTS ---\n";

    processEvents();

    // TEST: Display updated road network

    cout << "\n--- UPDATED ROAD NETWORK ---\n";
    displayRoads();

    // TEST: Check priority update

    cout << "\n--- UPDATED PACKAGE PRIORITY ---\n";

    p = findPackage(204);

    if (p != NULL) {
        cout << "Package 204 Priority: " << p->priority << endl;
        cout << "Package 204 Status: " << p->status << endl;
    }

    // TEST: Process empty queue

    cout << "\n--- EMPTY QUEUE TEST ---\n";
    processEvents();


    // ==========================================
    // 7. INVALID INPUT TESTING
    // ==========================================

    cout << "\n========== INVALID INPUT TESTING ==========\n";

    // Invalid vehicle ID

    cout << "\n--- INVALID VEHICLE ID ---\n";
    completeDeliveries(999);

    // Invalid priority value

    cout << "\n--- INVALID PRIORITY EVENT ---\n";
    enqueueEvent(4, 204, 0, 8);

    // Invalid breakdown vehicle ID

    cout << "\n--- INVALID BREAKDOWN EVENT ---\n";
    enqueueEvent(3, -1, 0, 0);

    processEvents();


    // ==========================================
    // 8. FINAL DELIVERY STATISTICS
    // ==========================================

    cout << "\n========== FINAL STATISTICS ==========\n";

    cout << "Total Delivered Packages: " << deliveredCount << endl;
    cout << "Delayed Packages: " << delayedCount << endl;
    cout << "Total Travel Cost: " << totalTravelCost << endl;
    cout << "Current Simulation Time: " << currentTime << endl;

    cout << "\n========== MEMBER 4 TESTING COMPLETED ==========\n";

    return 0;
}
