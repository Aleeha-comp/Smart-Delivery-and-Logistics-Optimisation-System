#include <iostream>
using namespace std;
#include "project.h"

Package* packageHead = NULL;
PriorityNode* priorityHead = NULL;

bool addPackage(int id, int destination, float weight, int priority, int deadline, int arrivalTime) {
    if (id <= 0 || destination < 0 || destination >= MAX_LOCATIONS ||
        weight <= 0 || priority < 1 || priority > 4 ||
        deadline < 0 || arrivalTime < 0 || deadline < arrivalTime) {
        cout << "Invalid package information.\n";
        return false;
    }
    if (findPackage(id) != NULL) {
        cout << "A package with this ID already exists.\n";
        return false;
    }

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

    if (packageHead == NULL) {
        packageHead = node;
    } else {
        Package* temp = packageHead;
        while (temp->next != NULL) temp = temp->next;
        temp->next = node;
    }

    cout << "Package added successfully.\n";
    return true;
}

Package* findPackage(int id) {
    Package* temp = packageHead;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void displayPackages() {
    if (packageHead == NULL) {
        cout << "No packages are available.\n";
        return;
    }

    cout << "\nID\tDestination\tWeight\tPriority\tDeadline\tArrival\tStatus\tVehicle\n";
    Package* temp = packageHead;
    while (temp != NULL) {
        cout << temp->id << "\t" << temp->destination << "\t\t"
             << temp->weight << "\t" << temp->priority << "\t\t"
             << temp->deadline << "\t\t" << temp->arrivalTime << "\t";

        if (temp->status == 0) cout << "Pending";
        else if (temp->status == 1) cout << "Assigned";
        else if (temp->status == 2) cout << "Delivered";
        else cout << "Cancelled";

        cout << "\t" << temp->vehicleID << "\n";
        temp = temp->next;
    }
}

void displayPendingPackages() {
    bool found = false;
    Package* temp = packageHead;

    cout << "\nPending Packages:\n";
    while (temp != NULL) {
        if (temp->status == 0) {
            cout << "Package ID: " << temp->id
                 << " | Destination: " << temp->destination
                 << " | Weight: " << temp->weight
                 << " | Priority: " << temp->priority
                 << " | Deadline: " << temp->deadline << "\n";
            found = true;
        }
        temp = temp->next;
    }

    if (!found) cout << "There are no pending packages.\n";
}

void insertPriority(int packageID, int priority, int deadline) {
    PriorityNode* check = priorityHead;
    while (check != NULL) {
        if (check->packageID == packageID) return;
        check = check->next;
    }

    PriorityNode* node = new PriorityNode;
    node->packageID = packageID;
    node->priority = priority;
    node->deadline = deadline;
    node->next = NULL;

    if (priorityHead == NULL ||
        priority > priorityHead->priority ||
        (priority == priorityHead->priority && deadline < priorityHead->deadline)) {
        node->next = priorityHead;
        priorityHead = node;
        return;
    }

    PriorityNode* temp = priorityHead;
    while (temp->next != NULL &&
           (temp->next->priority > priority ||
           (temp->next->priority == priority && temp->next->deadline <= deadline))) {
        temp = temp->next;
    }

    node->next = temp->next;
    temp->next = node;
}

int removeHighestPriority() {
    if (priorityHead == NULL) return -1;

    PriorityNode* temp = priorityHead;
    int id = temp->packageID;
    priorityHead = priorityHead->next;
    delete temp;
    return id;
}

void displayPriorityQueue() {
    if (priorityHead == NULL) {
        cout << "Priority queue is empty.\n";
        return;
    }

    cout << "\nPackage priority order (higher priority first, then earlier deadline):\n";
    PriorityNode* temp = priorityHead;
    while (temp != NULL) {
        cout << "Package " << temp->packageID
             << " | Priority " << temp->priority
             << " | Deadline " << temp->deadline << "\n";
        temp = temp->next;
    }
}

void clearPackageData() {
    while (packageHead != NULL) {
        Package* temp = packageHead;
        packageHead = packageHead->next;
        delete temp;
    }

    while (priorityHead != NULL) {
        PriorityNode* temp = priorityHead;
        priorityHead = priorityHead->next;
        delete temp;
    }
}
