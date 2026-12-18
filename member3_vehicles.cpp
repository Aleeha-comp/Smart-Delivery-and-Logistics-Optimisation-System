#include <iostream>
using namespace std;
#include "project.h"

Vehicle* vehicleHead = NULL;

bool addVehicle(int id, float capacity, int location) {
    if (id <= 0 || capacity <= 0 || location < 0 || location >= MAX_LOCATIONS) {
        cout << "Invalid vehicle information.\n";
        return false;
    }
    if (findVehicle(id) != NULL) {
        cout << "A vehicle with this ID already exists.\n";
        return false;
    }

    Vehicle* node = new Vehicle;
    node->id = id;
    node->capacity = capacity;
    node->currentLoad = 0;
    node->location = location;
    node->available = true;
    node->next = NULL;

    if (vehicleHead == NULL) {
        vehicleHead = node;
    } else {
        Vehicle* temp = vehicleHead;
        while (temp->next != NULL) temp = temp->next;
        temp->next = node;
    }

    cout << "Vehicle added successfully.\n";
    return true;
}

Vehicle* findVehicle(int id) {
    Vehicle* temp = vehicleHead;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void displayVehicles() {
    if (vehicleHead == NULL) {
        cout << "No vehicles are registered.\n";
        return;
    }

    cout << "\nID\tCapacity\tCurrent Load\tRemaining\tLocation\tAvailability\n";
    Vehicle* temp = vehicleHead;
    while (temp != NULL) {
        cout << temp->id << "\t" << temp->capacity << "\t\t"
             << temp->currentLoad << "\t\t"
             << temp->capacity - temp->currentLoad << "\t\t"
             << temp->location << "\t\t"
             << (temp->available ? "Available" : "Unavailable") << "\n";
        temp = temp->next;
    }
}

void assignOnePackage(Package* p) {
    if (p == NULL || p->status != 0) return;
    if (p->arrivalTime > currentTime) {
        cout << "Package " << p->id << " has not arrived yet.\n";
        return;
    }

    Vehicle* selected = NULL;
    int selectedDistance = INF;

    Vehicle* v = vehicleHead;
    while (v != NULL) {
        if (v->available && v->capacity - v->currentLoad >= p->weight) {
            int path[MAX_LOCATIONS], count = 0;
            int d = shortestPath(v->location, p->destination, path, count);
            if (d < selectedDistance) {
                selectedDistance = d;
                selected = v;
            }
        }
        v = v->next;
    }

    if (selected == NULL || selectedDistance == INF) {
        cout << "Package " << p->id
             << " remains pending: no available vehicle with enough capacity and a valid route.\n";
        return;
    }

    selected->currentLoad += p->weight;
    p->vehicleID = selected->id;
    p->status = 1;
    cout << "Package " << p->id << " assigned to vehicle "
         << selected->id << ".\n";
}

void assignPendingPackages() {
    // Rebuild priority queue so new arrivals and priority changes are included.
    while (priorityHead != NULL) removeHighestPriority();

    Package* p = packageHead;
    while (p != NULL) {
        if (p->status == 0 && p->arrivalTime <= currentTime)
            insertPriority(p->id, p->priority, p->deadline);
        p = p->next;
    }

    if (priorityHead == NULL) {
        cout << "There are no arrived pending packages to assign.\n";
        return;
    }

    while (priorityHead != NULL) {
        int id = removeHighestPriority();
        Package* item = findPackage(id);
        assignOnePackage(item);
    }
}

void handleBreakdown(int vehicleID) {
    Vehicle* v = findVehicle(vehicleID);
    if (v == NULL) {
        cout << "Vehicle not found.\n";
        return;
    }
    if (!v->available) {
        cout << "Vehicle is already unavailable.\n";
        return;
    }

    Package* p = packageHead;
    while (p != NULL) {
        if (p->status == 1 && p->vehicleID == vehicleID) {
            p->status = 0;
            p->vehicleID = -1;
            v->currentLoad -= p->weight;
        }
        p = p->next;
    }

    if (v->currentLoad < 0) v->currentLoad = 0;
    v->available = false;
    cout << "Vehicle " << vehicleID
         << " is unavailable. Its undelivered packages returned to pending.\n";
}

void cancelPackage(int packageID) {
    Package* p = findPackage(packageID);
    if (p == NULL) {
        cout << "Package not found.\n";
        return;
    }
    if (p->status == 2 || p->status == 3) {
        cout << "Delivered or already cancelled packages cannot be cancelled.\n";
        return;
    }

    if (p->status == 1) {
        Vehicle* v = findVehicle(p->vehicleID);
        if (v != NULL) {
            v->currentLoad -= p->weight;
            if (v->currentLoad < 0) v->currentLoad = 0;
        }
    }

    p->status = 3;
    p->vehicleID = -1;
    cout << "Package cancelled. Vehicle load was updated if it was assigned.\n";
}
