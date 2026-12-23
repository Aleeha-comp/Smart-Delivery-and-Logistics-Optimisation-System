
#include <iostream>
#include <iomanip>
#include <new>       // For bad_alloc exception
using namespace std;
#include "project.h"

Package* packageHead = NULL;
PriorityNode* priorityHead = NULL;


// ==========================================
// 1. ADD A NEW PACKAGE
// ==========================================

bool addPackage(int id, int destination, float weight,
                int priority, int deadline, int arrivalTime) {

    // Validate package ID
    if (id <= 0) {
        cout << "Invalid package ID. ID must be greater than 0.\n";
        return false;
    }

    // Validate destination
    if (!isValidLocation(destination)) {
        cout << "Invalid destination. Please enter a valid location.\n";
        return false;
    }

    // Validate weight
    if (weight <= 0) {
        cout << "Invalid package weight. Weight must be greater than 0.\n";
        return false;
    }

    // Validate priority
    if (priority < 1 || priority > 4) {
        cout << "Invalid priority. Priority must be between 1 and 4.\n";
        return false;
    }

    // Validate deadline
    if (deadline < 0) {
        cout << "Invalid deadline. Deadline cannot be negative.\n";
        return false;
    }

    // Validate arrival time
    if (arrivalTime < 0) {
        cout << "Invalid arrival time. Arrival time cannot be negative.\n";
        return false;
    }

    // Check for duplicate package ID
    if (findPackage(id) != NULL) {
        cout << "A package with this ID already exists.\n";
        return false;
    }

    // Create a new package node
    Package* node = NULL;

    try {
        node = new Package;
    }
    catch (const bad_alloc&) {
        cout << "Error: Not enough memory to add the package.\\n";
        return false;
    }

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

    cout << "\n============================== ALL PACKAGES ==============================\n";

    cout << left
         << setw(10) << "ID"
         << setw(20) << "Destination"
         << setw(12) << "Weight"
         << setw(12) << "Priority"
         << setw(14) << "Deadline"
         << setw(12) << "Arrival"
         << setw(14) << "Status"
         << setw(12) << "Vehicle"
         << "\n";

    cout << "-------------------------------------------------------------------------------\n";

    Package* temp = packageHead;

    while (temp != NULL) {

        cout << left
             << setw(10) << temp->id
             << setw(20) << getLocationName(temp->destination)
             << setw(12) << temp->weight
             << setw(12) << temp->priority
             << setw(14) << temp->deadline
             << setw(12) << temp->arrivalTime;

        if (temp->status == 0) {
            cout << setw(14) << "Pending";
        }
        else if (temp->status == 1) {
            cout << setw(14) << "Assigned";
        }
        else if (temp->status == 2) {
            cout << setw(14) << "Delivered";
        }
        else if (temp->status == 3) {
            cout << setw(14) << "Cancelled";
        }

        if (temp->vehicleID == -1) {
            cout << "None";
        }
        else {
            cout << temp->vehicleID;
        }

        cout << "\n";

        temp = temp->next;
    }

    cout << "-------------------------------------------------------------------------------\n";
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

    if (package->vehicleID == -1) {
        cout << "Vehicle ID: None\n";
    }
    else {
        cout << "Vehicle ID: " << package->vehicleID << "\n";
    }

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
        cout << "Cannot insert: Package does not exist.\n";
        return;
    }

    // Only pending packages can enter the priority queue
    if (package->status != 0) {
        cout << "Cannot insert: Package is not pending.\n";
        return;
    }

    // Check whether package is already in the queue
    PriorityNode* check = priorityHead;

    while (check != NULL) {

        if (check->packageID == packageID) {
            cout << "Package is already in the priority queue.\n";
            return;
        }

        check = check->next;
    }

    // Validate priority
    if (priority < 1 || priority > 4) {
        cout << "Invalid priority. Priority must be between 1 and 4.\n";
        return;
    }

    // Validate deadline
    if (deadline < 0) {
        cout << "Invalid deadline. Deadline cannot be negative.\n";
        return;
    }

    // Check whether supplied information matches package information
    if (priority != package->priority || deadline != package->deadline) {
        cout << "Priority or deadline does not match the package record.\n";
        return;
    }

    // Create a new priority node
    PriorityNode* node = NULL;

    try {
        node = new PriorityNode;
    }
    catch (const bad_alloc&) {
        cout << "Error: Not enough memory to insert the package into the priority queue.\\n";
        return;
    }

    node->packageID = packageID;
    node->priority = package->priority;
    node->deadline = package->deadline;
    node->next = NULL;

    // Insert at the beginning if it has the highest priority
    if (priorityHead == NULL ||
        node->priority > priorityHead->priority ||
        (node->priority == priorityHead->priority &&
         node->deadline < priorityHead->deadline)) {

        node->next = priorityHead;
        priorityHead = node;

        cout << "Package inserted into priority queue.\n";
        return;
    }

    // Find the correct position
    PriorityNode* temp = priorityHead;

    while (temp->next != NULL &&
           (temp->next->priority > node->priority ||
           (temp->next->priority == node->priority &&
            temp->next->deadline <= node->deadline))) {

        temp = temp->next;
    }

    // Insert the new node
    node->next = temp->next;
    temp->next = node;

    cout << "Package inserted into priority queue.\n";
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


// ==========================================
// 10. UPDATE PACKAGE PRIORITY
// ==========================================

void updatePackagePriority(int packageID, int newPriority) {

    // Find the package
    Package* package = findPackage(packageID);

    if (package == NULL) {
        cout << "Cannot update: Package does not exist.\n";
        return;
    }

    // Only pending packages can have their priority updated
    if (package->status != 0) {
        cout << "Cannot update: Package is not pending.\n";
        return;
    }

    // Validate new priority
    if (newPriority < 1 || newPriority > 4) {
        cout << "Invalid priority. Priority must be between 1 and 4.\n";
        return;
    }

    // Check whether the package is already in the priority queue
    bool wasInQueue = false;

    PriorityNode* temp = priorityHead;
    PriorityNode* previous = NULL;

    while (temp != NULL) {

        if (temp->packageID == packageID) {

            wasInQueue = true;

            // Remove its old priority queue node
            if (previous == NULL) {
                priorityHead = temp->next;
            }
            else {
                previous->next = temp->next;
            }

            delete temp;
            break;
        }

        previous = temp;
        temp = temp->next;
    }

    // Update the package's actual priority
    package->priority = newPriority;

    cout << "Package priority updated successfully.\n";

    // Reinsert it if it was already in the priority queue
    if (wasInQueue) {
        insertPriority(packageID, package->priority, package->deadline);
    }
}


// ==========================================
// 11. REMOVE PACKAGE FROM PRIORITY QUEUE BY ID
// ==========================================
void removePriorityByID(int packageID, bool showMessage) {

    if (priorityHead == NULL) {
        if (showMessage){
            cout << "Priority queue is empty.\n";
        }
        return;
    }

    PriorityNode* temp = priorityHead;
    PriorityNode* previous = NULL;

    // Search for the package in the priority queue
    while (temp != NULL) {

        if (temp->packageID == packageID) {

            // Remove the first node
            if (previous == NULL) {
                priorityHead = temp->next;
            }
            else {
                previous->next = temp->next;
            }

            delete temp;
            if (showMessage){
                cout << "Package removed from priority queue.\n";
            }
            return;
        }

        previous = temp;
        temp = temp->next;
    }

    if (showMessage){
        cout << "Package was not found in the priority queue.\n";
    }
    
}
