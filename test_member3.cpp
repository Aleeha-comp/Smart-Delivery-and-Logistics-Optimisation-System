
#include <iostream>
#include "project.h"

using namespace std;

// Global variable definitions for testing
int currentTime = 0;
int totalTravelCost = 0;
int deliveredCount = 0;
int delayedCount = 0;

int main()
{
    // INITIALIZATION
    currentTime = 0;
    initializeRoads();
    initializeLocationNames();

    setLocationName(0, "Warehouse");
    setLocationName(1, "Main Market");
    setLocationName(2, "University");
    setLocationName(3, "Hospital");
    setLocationName(4, "Airport");

    // Add roads for package routes
    addRoad(0, 1, 2);
    addRoad(1, 2, 2);
    addRoad(2, 3, 2);
    addRoad(3, 4, 2);

    cout << "\n========== VEHICLE TESTING ==========\n";

    // TEST 1: Add vehicles
    cout << "\n--- ADD VEHICLES ---\n";

    addVehicle(101, 100, 0);
    addVehicle(102, 80, 4);

    // TEST 2: Find vehicle
    cout << "\n--- FIND VEHICLE ---\n";

    Vehicle* v = findVehicle(101);

    if (v != NULL)
        cout << "Vehicle found: " << v->id << endl;
    else
        cout << "Vehicle not found.\n";

    // TEST 3: Display vehicles
    cout << "\n--- DISPLAY ALL VEHICLES ---\n";
    displayVehicles();

    // TEST 4: Display individual vehicle details
    cout << "\n--- VEHICLE DETAILS ---\n";
    displayVehicleDetails(101);

    // TEST 5: Calculate utilization
    cout << "\n--- VEHICLE UTILIZATION ---\n";
    cout << "Utilization: "
         << calculateVehicleUtilization(101) << "%\n";

    // TEST 6: Update vehicle
    cout << "\n--- UPDATE VEHICLE ---\n";
    updateVehicle(101, 120, 0);

    // TEST 7: Change availability
    cout << "\n--- CHANGE AVAILABILITY ---\n";
    changeVehicleAvailability(101, false);
    changeVehicleAvailability(101, true);

    // TEST 8: Remove an unused vehicle
    cout << "\n--- REMOVE VEHICLE ---\n";
    addVehicle(103, 50, 2);
    removeVehicle(103);

    cout << "\n========== PACKAGE ASSIGNMENT TESTING ==========\n";

    // TEST 9: Add packages
    cout << "\n--- ADD PACKAGES ---\n";

    addPackage(201, 1, 10, 3, 50, 0);
    addPackage(202, 2, 15, 2, 50, 0);

    // TEST 10: Assign pending packages
    cout << "\n--- ASSIGN PENDING PACKAGES ---\n";
    assignPendingPackages();

    // TEST 11: Display vehicles after assignment
    cout << "\n--- VEHICLES AFTER ASSIGNMENT ---\n";
    displayVehicles();

    // TEST 12: Display packages assigned to vehicle
    cout << "\n--- VEHICLE PACKAGES ---\n";
    displayVehiclePackages(101);

    // TEST 13: Display updated utilization
    cout << "\n--- UPDATED UTILIZATION ---\n";
    cout << "Vehicle 101: "
         << calculateVehicleUtilization(101) << "%\n";

    cout << "\n========== BREAKDOWN TESTING ==========\n";

    // TEST 14: Vehicle breakdown
    cout << "\n--- VEHICLE BREAKDOWN ---\n";
    handleBreakdown(101);

    // TEST 15: Display vehicles after breakdown
    cout << "\n--- VEHICLES AFTER BREAKDOWN ---\n";
    displayVehicles();

    // TEST 16: Display packages after reassignment
    cout << "\n--- PACKAGES AFTER BREAKDOWN ---\n";
    displayVehiclePackages(102);

    cout << "\n========== CANCELLATION TESTING ==========\n";

    // TEST 17: Cancel a package
    cout << "\n--- CANCEL PACKAGE ---\n";
    cancelPackage(201);

    // TEST 18: Display vehicles after cancellation
    cout << "\n--- VEHICLES AFTER CANCELLATION ---\n";
    displayVehicles();

    cout << "\n========== REMOVAL TESTING ==========\n";

    // TEST 19: Remove vehicles with no active deliveries
    cout << "\n--- REMOVE VEHICLES ---\n";
    removeVehicle(101);
    removeVehicle(102);

    displayVehicles();

    cout << "\n========== TESTING COMPLETED ==========\n";

    return 0;
}
