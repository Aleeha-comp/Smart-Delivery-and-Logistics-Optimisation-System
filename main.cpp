#include <iostream>
#include <limits>
using namespace std;
#include "project.h"

int currentTime = 0;
int totalTravelCost = 0;
int deliveredCount = 0;
int delayedCount = 0;

int readInteger(const char message[]) {
    int value;
    cout << message;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid whole number: ";
    }
    return value;
}

float readFloat(const char message[]) {
    float value;
    cout << message;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number: ";
    }
    return value;
}

void initializeSystem() {
    initializeRoads();
    eventQueue.front = 0;
    eventQueue.rear = 0;
    eventQueue.count = 0;
}

void addSampleData() {
    addRoad(0, 1, 4);
    addRoad(0, 2, 7);
    addRoad(1, 2, 2);
    addRoad(1, 3, 5);
    addRoad(2, 3, 3);
    addRoad(2, 4, 6);
    addRoad(3, 4, 2);
    addRoad(3, 5, 7);
    addRoad(4, 5, 3);

    addVehicle(101, 35, 0);
    addVehicle(102, 25, 0);

    addPackage(1, 3, 10, 3, 30, 0);
    addPackage(2, 4, 12, 4, 18, 0);
    addPackage(3, 5, 8, 2, 45, 0);
    addPackage(4, 2, 6, 1, 50, 0);
    addPackage(5, 1, 5, 4, 12, 0);
}

int main() {
    initializeSystem();
    addSampleData();

    int choice;
    do {
        cout << "\n========== SMART DELIVERY SYSTEM ==========\n";
        cout << "Simulated time: " << currentTime << "\n";
        cout << "1. Display all packages\n";
        cout << "2. Display pending packages\n";
        cout << "3. Display package priority order\n";
        cout << "4. Assign pending packages\n";
        cout << "5. Display vehicles\n";
        cout << "6. Display road network\n";
        cout << "7. Find shortest path\n";
        cout << "8. Display optimized route\n";
        cout << "9. Display baseline route\n";
        cout << "10. Add a package\n";
        cout << "11. Add a vehicle\n";
        cout << "12. Queue a road-block event\n";
        cout << "13. Queue a traffic event\n";
        cout << "14. Queue a vehicle-breakdown event\n";
        cout << "15. Queue a package-priority change\n";
        cout << "16. Process events and replan\n";
        cout << "17. Cancel a package\n";
        cout << "18. Complete deliveries for a vehicle\n";
        cout << "19. Compare route strategies\n";
        cout << "20. Display performance summary\n";
        cout << "21. Display package details\n";
        cout << "0. Exit\n";

        choice = readInteger("Enter your choice: ");

        if (choice == 1) {
            displayPackages();
        } else if (choice == 2) {
            displayPendingPackages();
        } else if (choice == 3) {
            // Rebuild the queue to show current pending packages only.
            while (removeHighestPriority() != -1) {}
            Package* p = packageHead;
            while (p != NULL) {
                if (p->status == 0 && p->arrivalTime <= currentTime)
                    insertPriority(p->id, p->priority, p->deadline);
                p = p->next;
            }
            displayPriorityQueue();
        } else if (choice == 4) {
            assignPendingPackages();
        } else if (choice == 5) {
            displayVehicles();
        } else if (choice == 6) {
            displayRoads();
        } else if (choice == 7) {
            int start = readInteger("Starting location (0-9): ");
            int finish = readInteger("Destination location (0-9): ");
            int path[MAX_LOCATIONS], count = 0;
            int cost = shortestPath(start, finish, path, count);
            if (cost == INF) {
                cout << "No route is available between these locations.\n";
            } else {
                cout << "Shortest path: ";
                for (int i = 0; i < count; i++) {
                    cout << path[i];
                    if (i < count - 1) cout << " -> ";
                }
                cout << "\nTravel cost: " << cost << "\n";
            }
        } else if (choice == 8 || choice == 9) {
            int id = readInteger("Enter vehicle ID: ");
            displayRoute(id, choice == 8);
        } else if (choice == 10) {
            int id = readInteger("Package ID: ");
            int destination = readInteger("Destination (0-9): ");
            float weight = readFloat("Weight: ");
            int priority = readInteger("Priority (1-4): ");
            int deadline = readInteger("Deadline: ");
            int arrival = readInteger("Arrival time: ");
            if (addPackage(id, destination, weight, priority, deadline, arrival))
                cout << "The new package will be considered when it has arrived.\n";
        } else if (choice == 11) {
            int id = readInteger("Vehicle ID: ");
            float capacity = readFloat("Capacity: ");
            int location = readInteger("Current location (0-9): ");
            addVehicle(id, capacity, location);
        } else if (choice == 12) {
            int a = readInteger("First road location: ");
            int b = readInteger("Second road location: ");
            enqueueEvent(1, a, b, 0);
        } else if (choice == 13) {
            int a = readInteger("First road location: ");
            int b = readInteger("Second road location: ");
            int extra = readInteger("Extra travel cost: ");
            enqueueEvent(2, a, b, extra);
        } else if (choice == 14) {
            int id = readInteger("Vehicle ID that became unavailable: ");
            enqueueEvent(3, id, 0, 0);
        } else if (choice == 15) {
            int id = readInteger("Package ID: ");
            int priority = readInteger("New priority (1-4): ");
            enqueueEvent(4, id, 0, priority);
        } else if (choice == 16) {
            processEvents();
        } else if (choice == 17) {
            int id = readInteger("Package ID to cancel: ");
            cancelPackage(id);
        } else if (choice == 18) {
            int id = readInteger("Vehicle ID: ");
            completeDeliveries(id);
        } else if (choice == 19) {
            int id = readInteger("Vehicle ID: ");
            compareStrategies(id);
        } else if (choice == 20) {
            cout << "\nTotal travel cost so far: " << totalTravelCost << "\n";
            cout << "Delivered packages: " << deliveredCount << "\n";
            cout << "Delayed delivered packages: " << delayedCount << "\n";
            if (deliveredCount > 0) {
                float onTime = (deliveredCount - delayedCount) * 100.0f / deliveredCount;
                cout << "On-time delivery percentage: " << onTime << "%\n";
            } else {
                cout << "On-time delivery percentage: Not available yet.\n";
            }
            displayPendingPackages();
            
        }else if (choice == 21) {

            int id = readInteger("Enter package ID: ");

            displayPackageDetails(id);
        }else if (choice != 0) {
            cout << "Invalid menu choice.\n";
        }

    } while (choice != 0);

    clearPackageData();
    while (vehicleHead != NULL) {
        Vehicle* temp = vehicleHead;
        vehicleHead = vehicleHead->next;
        delete temp;
    }

    cout << "Program closed. Memory released.\n";
    return 0;
}
