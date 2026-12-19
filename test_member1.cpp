
#include <iostream>
using namespace std;
#include "project.h"

// Global variables required for testing
int currentTime = 5;
int totalTravelCost = 0;
int deliveredCount = 0;
int delayedCount = 0;

int main() {

    cout << "\n========== MEMBER 1 TESTING ==========\n";

    // ======================================
    // TEST 1: INITIALIZE LOCATION NAMES
    // ======================================

    cout << "\n--- TEST 1: LOCATION NAMES ---\n";

    initializeRoads();

    setLocationName(0, "Warehouse");
    setLocationName(1, "Market");
    setLocationName(2, "University");
    setLocationName(3, "Hospital");
    setLocationName(4, "Airport");

    cout << "Location 1: " << getLocationName(1) << endl;


    // ======================================
    // TEST 2: ADD VALID PACKAGES
    // ======================================

    cout << "\n--- TEST 2: ADD PACKAGES ---\n";

    addPackage(101, 1, 10, 3, 20, 0);
    addPackage(102, 2, 15, 4, 15, 2);
    addPackage(103, 3, 5, 2, 30, 8);

    displayPackages();


    // ======================================
    // TEST 3: DUPLICATE PACKAGE ID
    // ======================================

    cout << "\n--- TEST 3: DUPLICATE ID ---\n";

    addPackage(101, 2, 5, 2, 20, 0);


    // ======================================
    // TEST 4: INVALID PACKAGE INFORMATION
    // ======================================

    cout << "\n--- TEST 4: INVALID INPUTS ---\n";

    addPackage(-1, 1, 10, 2, 20, 0);
    addPackage(104, 15, 10, 2, 20, 0);
    addPackage(105, 1, -5, 2, 20, 0);
    addPackage(106, 1, 10, 5, 20, 0);


    // ======================================
    // TEST 5: SOFT DEADLINE
    // ======================================

    cout << "\n--- TEST 5: SOFT DEADLINE ---\n";

    addPackage(107, 4, 8, 3, 2, 5);

    cout << "Package 107 should be added successfully ";
    cout << "even though its deadline is earlier than its arrival time.\n";


    // ======================================
    // TEST 6: FIND PACKAGE
    // ======================================

    cout << "\n--- TEST 6: FIND PACKAGE ---\n";

    Package* p = findPackage(102);

    if (p != NULL) {
        cout << "Package found: " << p->id << endl;
    }
    else {
        cout << "Package not found.\n";
    }

    p = findPackage(999);

    if (p == NULL) {
        cout << "Non-existing package was not found.\n";
    }


    // ======================================
    // TEST 7: DISPLAY ALL PACKAGES
    // ======================================

    cout << "\n--- TEST 7: DISPLAY ALL PACKAGES ---\n";

    displayPackages();


    // ======================================
    // TEST 8: DISPLAY PENDING PACKAGES
    // ======================================

    cout << "\n--- TEST 8: PENDING PACKAGES ---\n";

    displayPendingPackages();


    // ======================================
    // TEST 9: DISPLAY ONE PACKAGE DETAILS
    // ======================================

    cout << "\n--- TEST 9: PACKAGE DETAILS ---\n";

    displayPackageDetails(101);
    displayPackageDetails(999);


    // ======================================
    // TEST 10: PRIORITY QUEUE
    // ======================================

    cout << "\n--- TEST 10: PRIORITY QUEUE ---\n";

    insertPriority(101, 3, 20);
    insertPriority(102, 4, 15);
    insertPriority(103, 2, 30);
    insertPriority(107, 3, 2);

    displayPriorityQueue();


    // ======================================
    // TEST 11: PREVENT DUPLICATE QUEUE ENTRY
    // ======================================

    cout << "\n--- TEST 11: DUPLICATE QUEUE ENTRY ---\n";

    insertPriority(101, 4, 10);

    displayPriorityQueue();


    // ======================================
    // TEST 12: INVALID QUEUE ENTRIES
    // ======================================

    cout << "\n--- TEST 12: INVALID QUEUE ENTRIES ---\n";

    insertPriority(999, 4, 10);
    insertPriority(103, 5, 10);

    displayPriorityQueue();


    // ======================================
    // TEST 13: REMOVE HIGHEST PRIORITY
    // ======================================

    cout << "\n--- TEST 13: REMOVE HIGHEST PRIORITY ---\n";

    int removedID = removeHighestPriority();

    cout << "Removed Package ID: " << removedID << endl;

    displayPriorityQueue();

    // TEST: UPDATE PACKAGE PRIORITY

cout << "\n--- TEST: UPDATE PACKAGE PRIORITY ---\n";

updatePackagePriority(101, 4);

displayPriorityQueue();


// TEST: INVALID PRIORITY UPDATE

cout << "\n--- TEST: INVALID PRIORITY UPDATE ---\n";

updatePackagePriority(101, 5);


// TEST: REMOVE PACKAGE BY ID

cout << "\n--- TEST: REMOVE PACKAGE BY ID ---\n";

removePriorityByID(102);

displayPriorityQueue();


// TEST: REMOVE NON-EXISTING PACKAGE FROM QUEUE

cout << "\n--- TEST: REMOVE NON-EXISTING QUEUE ENTRY ---\n";

removePriorityByID(999);


    // ======================================
    // TEST 14: CLEAR PACKAGE DATA
    // ======================================

    cout << "\n--- TEST 14: CLEAR PACKAGE DATA ---\n";

    clearPackageData();

    displayPackages();
    displayPriorityQueue();


    // ======================================
    // TEST 15: REMOVE FROM EMPTY QUEUE
    // ======================================

    cout << "\n--- TEST 15: EMPTY PRIORITY QUEUE ---\n";

    removedID = removeHighestPriority();

    cout << "Removed Package ID: " << removedID << endl;


    cout << "\n========== TESTING COMPLETED ==========\n";

    return 0;
}
