#include "project.h"
#include <iostream>
using namespace std;

// Global vehicle linked list
Vehicle* vehicleHead = NULL;

// ==========================================
// 1. ADD A NEW VEHICLE
// ==========================================

bool addVehicle(int id, float capacity, int location)
{
    if (id <= 0)
    {
        cout << "Invalid vehicle ID.\n";
        return false;
    }

    if (capacity <= 0)
    {
        cout << "Vehicle capacity must be greater than zero.\n";
        return false;
    }

    if (location < 0 || location >= MAX_LOCATIONS)
    {
        cout << "Invalid vehicle location.\n";
        return false;
    }

    if (findVehicle(id) != NULL)
    {
        cout << "A vehicle with this ID already exists.\n";
        return false;
    }

    Vehicle* newVehicle = new Vehicle;

    newVehicle->id = id;
    newVehicle->capacity = capacity;
    newVehicle->currentLoad = 0;
    newVehicle->location = location;
    newVehicle->available = true;
    newVehicle->next = NULL;

    if (vehicleHead == NULL)
    {
        vehicleHead = newVehicle;
    }
    else
    {
        Vehicle* temp = vehicleHead;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newVehicle;
    }

    cout << "Vehicle added successfully.\n";
    return true;
}


// ==========================================
// 2. FIND VEHICLE BY ID
// ==========================================

Vehicle* findVehicle(int id)
{
    Vehicle* temp = vehicleHead;

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}


// ==========================================
// 3. CALCULATE VEHICLE UTILIZATION
// ==========================================

float calculateVehicleUtilization(int id)
{
    Vehicle* vehicle = findVehicle(id);

    if (vehicle == NULL)
    {
        return -1;
    }

    if (vehicle->capacity <= 0)
    {
        return 0;
    }

    return (vehicle->currentLoad / vehicle->capacity) * 100.0f;
}


// ==========================================
// 4. DISPLAY ALL VEHICLES
// ==========================================

void displayVehicles()
{
    if (vehicleHead == NULL)
    {
        cout << "\nNo vehicles are registered.\n";
        return;
    }

    Vehicle* temp = vehicleHead;

    cout << "\n========== VEHICLE LIST ==========\n";

    while (temp != NULL)
    {
        float remaining = temp->capacity - temp->currentLoad;

        float utilization =
            (temp->currentLoad / temp->capacity) * 100.0f;

        cout << "\nVehicle ID: " << temp->id;
        cout << "\nCapacity: " << temp->capacity;
        cout << "\nCurrent Load: " << temp->currentLoad;
        cout << "\nRemaining Capacity: " << remaining;
        cout << "\nUtilization: " << utilization << "%";
        cout << "\nLocation: " << getLocationName(temp->location);
        if (temp->available)
        {
            cout << "\nAvailability: Available";
        }
        else
        {
            cout << "\nAvailability: Unavailable";
        }

        cout << "\n----------------------------------\n";

        temp = temp->next;
    }
}


// ==========================================
// 5. DISPLAY DETAILS OF ONE VEHICLE
// ==========================================

void displayVehicleDetails(int id)
{
    Vehicle* vehicle = findVehicle(id);

    if (vehicle == NULL)
    {
        cout << "Vehicle not found.\n";
        return;
    }

    cout << "\n========== VEHICLE DETAILS ==========\n";

    cout << "Vehicle ID: " << vehicle->id << endl;
    cout << "Capacity: " << vehicle->capacity << endl;
    cout << "Current Load: " << vehicle->currentLoad << endl;
    cout << "Remaining Capacity: "
         << vehicle->capacity - vehicle->currentLoad << endl;

    cout << "Utilization: "
         << calculateVehicleUtilization(id) << "%\n";

    cout << "Location: " << getLocationName(vehicle->location) << endl;

    if (vehicle->available)
    {
        cout << "Status: Available\n";
    }
    else
    {
        cout << "Status: Unavailable\n";
    }

    cout << "=====================================\n";
}


// ==========================================
// 6. DISPLAY PACKAGES ASSIGNED TO A VEHICLE
// ==========================================

void displayVehiclePackages(int vehicleID)
{
    Vehicle* vehicle = findVehicle(vehicleID);

    if (vehicle == NULL)
    {
        cout << "Vehicle not found.\n";
        return;
    }

    Package* temp = packageHead;
    bool found = false;

    cout << "\nPackages assigned to Vehicle "
         << vehicleID << ":\n";

    while (temp != NULL)
    {
        if (temp->vehicleID == vehicleID && temp->status == 1)
        {
            cout << "\nPackage ID: " << temp->id;
            cout << "\nDestination: " << temp->destination;
            cout << "\nWeight: " << temp->weight;
            cout << "\nPriority: " << temp->priority;
            cout << "\nDeadline: " << temp->deadline;
            cout << "\n-------------------------\n";

            found = true;
        }

        temp = temp->next;
    }

    if (!found)
    {
        cout << "No active packages assigned to this vehicle.\n";
    }
}


// ==========================================
// 7. CHANGE VEHICLE AVAILABILITY
// ==========================================

bool changeVehicleAvailability(int id, bool newAvailability)
{
    Vehicle* vehicle = findVehicle(id);

    if (vehicle == NULL)
    {
        cout << "Vehicle not found.\n";
        return false;
    }

    if (newAvailability == false)
    {
        Package* temp = packageHead;

        while (temp != NULL)
        {
            if (temp->vehicleID == id && temp->status == 1)
            {
                cout << "Vehicle has active deliveries.\n";
                cout << "Use the breakdown function if it has become unavailable.\n";
                return false;
            }

            temp = temp->next;
        }
    }

    vehicle->available = newAvailability;

    cout << "Vehicle availability updated successfully.\n";

    return true;
}


// ==========================================
// 8. REMOVE A VEHICLE
// ==========================================

bool removeVehicle(int id)
{
    Vehicle* temp = vehicleHead;
    Vehicle* previous = NULL;

    while (temp != NULL && temp->id != id)
    {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Vehicle not found.\n";
        return false;
    }

    Package* package = packageHead;

    while (package != NULL)
    {
        if (package->vehicleID == id && package->status == 1)
        {
            cout << "Cannot remove vehicle with active deliveries.\n";
            return false;
        }

        package = package->next;
    }

    if (previous == NULL)
    {
        vehicleHead = temp->next;
    }
    else
    {
        previous->next = temp->next;
    }

    delete temp;

    cout << "Vehicle removed successfully.\n";

    return true;
}


// ==========================================
// 9. ASSIGN ONE PACKAGE TO A VEHICLE
// ==========================================

// ASSIGN ONE PACKAGE TO THE BEST AVAILABLE VEHICLE

void assignOnePackage(Package* p)
{
    // Step 1: Validate package

    if (p == NULL)
    {
        cout << "Invalid package.\n";
        return;
    }

    if (p->status != 0)
    {
        cout << "Package " << p->id
             << " is not pending.\n";
        return;
    }

    if (p->arrivalTime > currentTime)
    {
        cout << "Package " << p->id
             << " has not arrived yet.\n";
        return;
    }


    // Step 2: Prepare vehicle selection

    Vehicle* selected = NULL;
    int selectedDistance = INF;

    int bestPath[MAX_LOCATIONS];
    int bestPathCount = 0;

    Vehicle* v = vehicleHead;


    // Step 3: Search all registered vehicles

    while (v != NULL)
    {
        float remainingCapacity =
            v->capacity - v->currentLoad;


        // Step 4: Check vehicle availability and capacity

        if (v->available == true &&
            v->capacity > 0 &&
            remainingCapacity >= p->weight)
        {
            // Step 5: Calculate shortest path using Dijkstra

            int path[MAX_LOCATIONS];
            int count = 0;

            int distance = shortestPath(
                v->location,
                p->destination,
                path,
                count
            );


            // Step 6: Ignore unreachable destinations

            if (distance >= 0 && distance < INF)
            {
                // Step 6.1: Check deadline feasibility

                int estimatedArrival = currentTime + distance;

                if (estimatedArrival > p->deadline)
                {
                    v = v->next;
                    continue;
                }

                bool selectVehicle = false;


                // Step 7: Select first suitable vehicle

                if (selected == NULL)
                {
                    selectVehicle = true;
                }


                // Step 8: Prefer vehicle with shorter distance

                else if (distance < selectedDistance)
                {
                    selectVehicle = true;
                }


                // Step 9: If distances are equal,
                // prefer lower vehicle utilisation

                else if (distance == selectedDistance)
                {
                    float currentUtilization =
                        (float)v->currentLoad /
                        v->capacity * 100.0f;

                    float selectedUtilization =
                        (float)selected->currentLoad /
                        selected->capacity * 100.0f;

                    if (currentUtilization < selectedUtilization)
                    {
                        selectVehicle = true;
                    }
                }


                // Step 10: Update best vehicle and save route

                if (selectVehicle)
                {
                    selected = v;
                    selectedDistance = distance;

                    bestPathCount = count;

                    for (int i = 0; i < count; i++)
                    {
                        bestPath[i] = path[i];
                    }
                }
            }
        }

        v = v->next;
    }


    // Step 11: Check if a suitable vehicle was found

    if (selected == NULL)
    {
        cout << "\nPackage " << p->id
             << " remains pending.\n";

        cout << "No vehicle meets the capacity, route, "
            << "and deadline requirements.\n";

        return;
    }


    // Step 12: Assign package to selected vehicle

    selected->currentLoad += p->weight;

    p->vehicleID = selected->id;
    p->status = 1;


    // Step 13: Display assignment information

    cout << "\nPackage " << p->id
         << " assigned successfully.\n";

    cout << "Assigned Vehicle: "
         << selected->id << endl;

    cout << "Package Weight: "
         << p->weight << endl;

    cout << "Vehicle Remaining Capacity: "
         << selected->capacity -
            selected->currentLoad << endl;

    cout << "Estimated Travel Distance: "
         << selectedDistance << endl;


    // Step 14: Display shortest route

    cout << "Shortest Route: ";

    for (int i = 0; i < bestPathCount; i++)
    {
        cout << bestPath[i];

        if (i < bestPathCount - 1)
        {
            cout << " -> ";
        }
    }

    cout << endl;
}

// ==========================================
// 10. ASSIGN PENDING PACKAGES IN PRIORITY ORDER
// ==========================================

void assignPendingPackages()
{
    // Step 1: Clear the previous priority queue

    while (priorityHead != NULL)
    {
        removeHighestPriority();
    }


    // Step 2: Find all arrived pending packages

    Package* temp = packageHead;

    while (temp != NULL)
    {
        if (temp->status == 0 &&
            temp->arrivalTime <= currentTime)
        {
            insertPriority(
                temp->id,
                temp->priority,
                temp->deadline
            );
        }

        temp = temp->next;
    }


    // Step 3: Check whether any packages are available

    if (priorityHead == NULL)
    {
        cout << "\nThere are no arrived pending packages to assign.\n";
        return;
    }


    // Step 4: Initialize assignment counters

    int assignedCount = 0;
    int unsuccessfulCount = 0;


    cout << "\n========== PACKAGE ASSIGNMENT ==========\n";


    // Step 5: Process packages in priority order

    while (priorityHead != NULL)
    {
        // Get the ID of the highest-priority package

        int id = removeHighestPriority();


        // Find the actual package in the package linked list

        Package* item = findPackage(id);


        // Step 6: Validate the package

        if (item != NULL && item->status == 0)
        {
            // Try to assign the package

            assignOnePackage(item);


            // Step 7: Check whether assignment succeeded

            if (item->status == 1)
            {
                assignedCount++;
            }
            else
            {
                unsuccessfulCount++;
            }
        }
    }


    // Step 8: Display final assignment summary

    cout << "\n========== ASSIGNMENT SUMMARY ==========\n";

    cout << "Successfully assigned packages: "
         << assignedCount << endl;

    cout << "Packages not assigned: "
         << unsuccessfulCount << endl;

    cout << "========================================\n";
}


// ==========================================
// 11. HANDLE VEHICLE BREAKDOWN
// ==========================================

void handleBreakdown(int vehicleID)
{
    Vehicle* vehicle = findVehicle(vehicleID);

    if (vehicle == NULL)
    {
        cout << "Vehicle not found.\n";
        return;
    }

    if (vehicle->available == false)
    {
        cout << "Vehicle is already unavailable.\n";
        return;
    }

    Package* temp = packageHead;

    int releasedPackages = 0;

    while (temp != NULL)
    {
        if (temp->vehicleID == vehicleID && temp->status == 1)
        {
            vehicle->currentLoad -= temp->weight;

            temp->vehicleID = -1;
            temp->status = 0;

            releasedPackages++;
        }

        temp = temp->next;
    }

    if (vehicle->currentLoad < 0)
    {
        vehicle->currentLoad = 0;
    }

    vehicle->available = false;

    cout << "\nVehicle " << vehicleID << " has broken down.\n";

    cout << releasedPackages
         << " package(s) returned to pending status.\n";

   if (releasedPackages > 0)
    {
        cout << "Attempting reassignment...\n";

        assignPendingPackages();
    }
    else
    {
        cout << "No assigned packages found on this vehicle.\n";
        cout << "No packages need reassignment.\n";
    }
}
// ==========================================
// 12. UPDATE VEHICLE INFORMATION
// ==========================================
bool updateVehicle(int id, float newCapacity, int newLocation)
{
    Vehicle* vehicle = findVehicle(id);

    if (vehicle == NULL)
    {
        cout << "Vehicle not found.\n";
        return false;
    }

    if (newCapacity <= 0)
    {
        cout << "Capacity must be greater than zero.\n";
        return false;
    }

    if (newLocation < 0 || newLocation >= MAX_LOCATIONS)
    {
        cout << "Invalid location.\n";
        return false;
    }

    if (newCapacity < vehicle->currentLoad)
    {
        cout << "New capacity cannot be less than current load.\n";
        return false;
    }

    if (newLocation != vehicle->location)
    {
        Package* temp = packageHead;

        while (temp != NULL)
        {
            if (temp->vehicleID == id && temp->status == 1)
            {
                cout << "Cannot change location while vehicle has active deliveries.\n";
                return false;
            }

            temp = temp->next;
        }
    }

    vehicle->capacity = newCapacity;
    vehicle->location = newLocation;

    cout << "Vehicle information updated successfully.\n";

    return true;
}
// ==========================================
// 13. CANCEL A PACKAGE
// ==========================================

void cancelPackage(int packageID)
{
    Package* package = findPackage(packageID);

    if (package == NULL)
    {
        cout << "Package not found.\n";
        return;
    }

    if (package->status == 2)
    {
        cout << "Delivered package cannot be cancelled.\n";
        return;
    }

    if (package->status == 3)
    {
        cout << "Package is already cancelled.\n";
        return;
    }

    // If package was assigned, release its vehicle capacity.

    if (package->status == 1)
    {
        Vehicle* vehicle = findVehicle(package->vehicleID);

       if (vehicle != NULL){
            if (vehicle->currentLoad >= package->weight)
            {
                vehicle->currentLoad -= package->weight;
            }
            else
            {
                cout << "Warning: Vehicle load is inconsistent.\n";
        
            }
        }
    }
    removePriorityByID(packageID);
    package->status = 3;
    package->vehicleID = -1;

    cout << "Package " << packageID
         << " cancelled successfully.\n";
}