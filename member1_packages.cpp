#include <iostream>
using namespace std;
#include "project.h"

Package* packageHead = NULL;
PriorityNode* priorityHead = NULL;


// ==========================================
// 1. ADD A NEW PACKAGE
// ==========================================

bool addPackage(int id, int destination, float weight,
                int priority, int deadline, int arrivalTime) {

    // Validate package information
    if (id <= 0 || !isValidLocation(destination) ||
        weight <= 0 || priority < 1 || priority > 4 ||
        deadline < 0 || arrivalTime < 0) {

        cout << "Invalid package information.\n";
        return false;
    }

    // Check for duplicate package ID
    if (findPackage(id) != NULL) {
        cout << "A package with this ID already exists.\n";
        return false;
    }

    // Create a new package node
    Package* node = new Package;

    node->id = id;
    node->destination = destination;
    node->weight = weight;
    node->priority = priority;
    node->deadline = deadline;
    node->arrivalTime = arrivalTime;
    node->status = 0;
    node->vehicleID = -1;
    node->next = NULL;

    // Insert package at the end of the linked list
    if (packageHead == NULL) {
        packageHead = node;
    }
    else {
        Package* temp = packageHead;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = node;
    }

    cout << "Package added successfully.\n";
    return true;
}


// ==========================================
// 2. FIND PACKAGE BY ID
// ==========================================

Package* findPackage(int id) {

    Package* temp = packageHead;

    while (temp != NULL) {

        if (temp->id == id) {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}


// ==========================================
// 3. DISPLAY ALL PACKAGES
// ==========================================

void displayPackages() {

    if (packageHead == NULL) {
        cout << "No packages are available.\n";
        return;
    }

    cout << "\n========== ALL PACKAGES ==========\n";

    cout << "ID\tDestination\tWeight\tPriority\tDeadline\tArrival\tStatus\tVehicle\n";

    Package* temp = packageHead;

    while (temp != NULL) {

        cout << temp->id << "\t"
             << getLocationName(temp->destination) << "\t"
             << temp->weight << "\t"
             << temp->priority << "\t\t"
             << temp->deadline << "\t\t"
             << temp->arrivalTime << "\t";

        if (temp->status == 0) {
            cout << "Pending";
        }
        else if (temp->status == 1) {
            cout << "Assigned";
        }
        else if (temp->status == 2) {
            cout << "Delivered";
        }
        else if (temp->status == 3) {
            cout << "Cancelled";
        }

        cout << "\t" << temp->vehicleID << "\n";

        temp = temp->next;
    }
}


// ==========================================
// 4. DISPLAY PENDING PACKAGES
// ==========================================

void displayPendingPackages() {

    bool found = false;

    Package* temp = packageHead;

    cout << "\n========== PENDING PACKAGES ==========\n";

    while (temp != NULL) {

        if (temp->status == 0) {

            cout << "\nPackage ID: " << temp->id;

            cout << "\nDestination: "
                 << getLocationName(temp->destination);

            cout << "\nWeight: " << temp->weight;

            cout << "\nPriority: " << temp->priority;

            cout << "\nDeadline: " << temp->deadline;

            cout << "\nArrival Time: " << temp->arrivalTime;

            // Check whether the package has arrived
            if (temp->arrivalTime <= currentTime) {
                cout << "\nArrival Status: Arrived";
            }
            else {
                cout << "\nArrival Status: Not Arrived Yet";
            }

            cout << "\n-----------------------------------\n";

            found = true;
        }

        temp = temp->next;
    }

    if (!found) {
        cout << "There are no pending packages.\n";
    }
}


// ==========================================
// 5. DISPLAY DETAILS OF ONE PACKAGE
// ==========================================

void displayPackageDetails(int id) {

    Package* package = findPackage(id);

    if (package == NULL) {
        cout << "Package not found.\n";
        return;
    }

    cout << "\n========== PACKAGE DETAILS ==========\n";

    cout << "Package ID: " << package->id << "\n";

    cout << "Destination: "
         << getLocationName(package->destination) << "\n";

    cout << "Weight: " << package->weight << "\n";

    cout << "Priority: " << package->priority << "\n";

    cout << "Deadline: " << package->deadline << "\n";

    cout << "Arrival Time: " << package->arrivalTime << "\n";

    cout << "Vehicle ID: " << package->vehicleID << "\n";

    cout << "Status: ";

    if (package->status == 0) {
        cout << "Pending\n";
    }
    else if (package->status == 1) {
        cout << "Assigned\n";
    }
    else if (package->status == 2) {
        cout << "Delivered\n";
    }
    else if (package->status == 3) {
        cout << "Cancelled\n";
    }

    cout << "=====================================\n";
}


// ==========================================
// 6. INSERT PACKAGE INTO PRIORITY QUEUE
// ==========================================

void insertPriority(int packageID, int priority, int deadline) {

    // Check whether the package exists
    Package* package = findPackage(packageID);

    if (package == NULL) {
        return;
    }

    // Only pending packages can enter the priority queue
    if (package->status != 0) {
        return;
    }

    // Validate priority
    if (priority < 1 || priority > 4) {
        return;
    }

    // Check whether package is already in the queue
    PriorityNode* check = priorityHead;

    while (check != NULL) {

        if (check->packageID == packageID) {
            return;
        }

        check = check->next;
    }

    // Create a new priority node
    PriorityNode* node = new PriorityNode;

    node->packageID = packageID;
    node->priority = priority;
    node->deadline = deadline;
    node->next = NULL;

    // Insert at the beginning if it has the highest priority
    if (priorityHead == NULL ||
        priority > priorityHead->priority ||
        (priority == priorityHead->priority &&
         deadline < priorityHead->deadline)) {

        node->next = priorityHead;
        priorityHead = node;

        return;
    }

    // Find the correct position
    PriorityNode* temp = priorityHead;

    while (temp->next != NULL &&
           (temp->next->priority > priority ||
           (temp->next->priority == priority &&
            temp->next->deadline <= deadline))) {

        temp = temp->next;
    }

    // Insert the new node
    node->next = temp->next;
    temp->next = node;
}


// ==========================================
// 7. REMOVE HIGHEST PRIORITY PACKAGE
// ==========================================

int removeHighestPriority() {

    if (priorityHead == NULL) {
        return -1;
    }

    PriorityNode* temp = priorityHead;

    int id = temp->packageID;

    priorityHead = priorityHead->next;

    delete temp;

    return id;
}


// ==========================================
// 8. DISPLAY PRIORITY QUEUE
// ==========================================

void displayPriorityQueue() {

    if (priorityHead == NULL) {
        cout << "Priority queue is empty.\n";
        return;
    }

    cout << "\n========== PACKAGE PRIORITY ORDER ==========\n";

    cout << "Higher priority comes first.\n";
    cout << "For equal priorities, earlier deadlines come first.\n";

    PriorityNode* temp = priorityHead;

    while (temp != NULL) {

        cout << "\nPackage ID: " << temp->packageID;

        cout << "\nPriority: " << temp->priority;

        cout << "\nDeadline: " << temp->deadline;

        cout << "\n-----------------------------------\n";

        temp = temp->next;
    }
}


// ==========================================
// 9. CLEAR PACKAGE DATA
// ==========================================

void clearPackageData() {

    // Delete all package nodes
    while (packageHead != NULL) {

        Package* temp = packageHead;

        packageHead = packageHead->next;

        delete temp;
    }

    // Delete all priority queue nodes
    while (priorityHead != NULL) {

        PriorityNode* temp = priorityHead;

        priorityHead = priorityHead->next;

        delete temp;
    }

    cout << "Package data cleared successfully.\n";
}