#include <iostream>
#include <stdexcept>
#include <limits>
using namespace std;
#include "project.h"

namespace {
int safeAddDelivery(int a, int b) {
    if ((b > 0 && a > numeric_limits<int>::max() - b) ||
        (b < 0 && a < numeric_limits<int>::min() - b)) {
        throw overflow_error("integer addition overflow");
    }
    return a + b;
}
}

EventQueue eventQueue;

// 1. Add an event to the queue

bool enqueueEvent(int type, int first, int second, int value) {
    try {

        // Validate event type
        if (type < 1 || type > 4) {
            cout << "Invalid event type.\n";
            return false;
        }

        // Validate road locations
        if (type == 1 || type == 2) {
            if (first < 0 || first >= MAX_LOCATIONS ||
                second < 0 || second >= MAX_LOCATIONS ||
                first == second) {
                cout << "Invalid road locations.\n";
                return false;
            }
        }

        // Validate traffic value
        if (type == 2 && value <= 0) {
            cout << "Invalid traffic value.\n";
            return false;
}

        if (eventQueue.count == MAX_EVENTS) {
            cout << "Event queue is full. Event was not added.\n";
            return false;
        }

        eventQueue.items[eventQueue.rear].type = type;
        eventQueue.items[eventQueue.rear].first = first;
        eventQueue.items[eventQueue.rear].second = second;
        eventQueue.items[eventQueue.rear].value = value;

        eventQueue.rear = (eventQueue.rear + 1) % MAX_EVENTS;
        eventQueue.count++;

        cout << "Event added to the queue.\n";
        return true;
    }
    catch (const exception& e) {
        cout << "Error adding event: " << e.what() << endl;
        return false;
    }
}


// 2. Remove an event from the queue

bool dequeueEvent(Event& e) {
    try {
        if (eventQueue.count == 0)
            return false;

        e = eventQueue.items[eventQueue.front];

        eventQueue.front = (eventQueue.front + 1) % MAX_EVENTS;
        eventQueue.count--;

        return true;
    }
    catch (const exception& e) {
        cout << "Error removing event: " << e.what() << endl;
        return false;
    }
}


// 3. Display vehicle route

void displayRoute(int vehicleID, bool optimized) {
    try {
        // Step 1: Validate vehicle

        Vehicle* v = findVehicle(vehicleID);

        if (vehicleID <= 0 || v == NULL) {
            cout << "Invalid vehicle ID or vehicle not found.\n";
            return;
        }

        if (v->location < 0 || v->location >= MAX_LOCATIONS) {
            cout << "Invalid vehicle location.\n";
            return;
        }

        int current = v->location;
        int totalCost = 0;
        bool visited[MAX_LOCATIONS] = {false};
        bool foundAny = false;

        cout << (optimized ? "\nProposed nearest-destination route: " :
                             "\nBaseline package-list route: ");

        // Step 2: Display baseline route

        if (!optimized) {
            Package* p = packageHead;

            while (p != NULL) {
                if (p->status == 1 && p->vehicleID == vehicleID) {

                    if (p->destination < 0 ||
                        p->destination >= MAX_LOCATIONS) {
                        cout << "\nInvalid destination for package "
                             << p->id << ".\n";
                        p = p->next;
                        continue;
                    }

                    if (!visited[p->destination]) {
                        int path[MAX_LOCATIONS], count = 0;
                        int d = shortestPath(current, p->destination, path, count);

                        if (d != INF) {
                            for (int i = 0; i < count; i++) {
                                if (i == 0 && foundAny) continue;

                                cout << path[i];

                                if (i < count - 1)
                                    cout << " -> ";
                            }

                            totalCost = safeAddDelivery(totalCost, d);
                            current = p->destination;
                            visited[p->destination] = true;
                            foundAny = true;
                        }
                    }
                }

                p = p->next;
            }
        }

        // Step 3: Display optimized nearest-destination route

        else {
            for (int step = 0; step < MAX_LOCATIONS; step++) {
                int best = -1;
                int bestDistance = INF;

                Package* p = packageHead;

                while (p != NULL) {
                    if (p->status == 1 && p->vehicleID == vehicleID) {

                        if (p->destination < 0 ||
                            p->destination >= MAX_LOCATIONS) {
                            cout << "\nInvalid destination for package "
                                 << p->id << ".\n";
                            p = p->next;
                            continue;
                        }

                        if (!visited[p->destination]) {
                            int path[MAX_LOCATIONS], count = 0;
                            int d = shortestPath(current, p->destination, path, count);

                            if (d < bestDistance) {
                                bestDistance = d;
                                best = p->destination;
                            }
                        }
                    }

                    p = p->next;
                }

                if (best == -1)
                    break;

                int path[MAX_LOCATIONS], count = 0;
                shortestPath(current, best, path, count);

                for (int i = 0; i < count; i++) {
                    if (i == 0 && foundAny) continue;

                    cout << path[i];

                    if (i < count - 1)
                        cout << " -> ";
                }

                totalCost = safeAddDelivery(totalCost, bestDistance);
                current = best;
                visited[best] = true;
                foundAny = true;
            }
        }

        // Step 4: Display final route cost

        if (!foundAny)
            cout << "No assigned destinations.";

        cout << "\nEstimated travel cost: " << totalCost << "\n";
    }
    catch (const overflow_error& e) {
        cout << "\nRoute calculation error: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "\nError displaying route: " << e.what() << endl;
    }
}

// 4. Complete vehicle deliveries

void completeDeliveries(int vehicleID) {
    try {
        Vehicle* v = findVehicle(vehicleID);

        if (v == NULL) {
            cout << "Vehicle not found.\n";
            return;
        }

        if (!v->available) {
            cout << "This vehicle is unavailable and cannot complete deliveries.\n";
            return;
        }

        if (v->location < 0 || v->location >= MAX_LOCATIONS) {
            cout << "Invalid vehicle location.\n";
            return;
        }

        int deliveredNow = 0;
        int current = v->location;
        int runCost = 0;
        bool visited[MAX_LOCATIONS] = {false};

        // Step 1: Find the nearest assigned destination

        for (int step = 0; step < MAX_LOCATIONS; step++) {
            int best = -1;
            int bestDistance = INF;

            Package* p = packageHead;

            while (p != NULL) {
                if (p->status == 1 && p->vehicleID == vehicleID) {

                    if (p->destination < 0 ||
                        p->destination >= MAX_LOCATIONS) {
                        cout << "Invalid destination for package "
                             << p->id << ".\n";
                        p = p->next;
                        continue;
                    }

                    if (!visited[p->destination]) {
                        int path[MAX_LOCATIONS], count = 0;
                        int d = shortestPath(current, p->destination, path, count);

                        if (d < bestDistance) {
                            bestDistance = d;
                            best = p->destination;
                        }
                    }
                }

                p = p->next;
            }

            if (best == -1)
                break;

            // Step 2: Update route and travel cost

            int path[MAX_LOCATIONS], count = 0;
            shortestPath(current, best, path, count);

            runCost = safeAddDelivery(runCost, bestDistance);
            current = best;
            visited[best] = true;

            // Step 3: Complete packages at the selected destination

            p = packageHead;

            while (p != NULL) {
                if (p->status == 1 && p->vehicleID == vehicleID &&
                    p->destination == best) {

                    int deliveryTime = safeAddDelivery(currentTime, runCost);

                    p->status = 2;
                    p->vehicleID = -1;
                    v->currentLoad -= p->weight;

                    deliveredNow++;
                    deliveredCount++;

                    if (deliveryTime > p->deadline) {
                        delayedCount++;
                        cout << "Package " << p->id << " delivered late.\n";
                    }
                    else {
                        cout << "Package " << p->id << " delivered on time.\n";
                    }
                }

                p = p->next;
            }
        }

        // Step 4: Update vehicle and delivery information

        int newTotalTravelCost = safeAddDelivery(totalTravelCost, runCost);
        int newCurrentTime = safeAddDelivery(currentTime, runCost);

        if (v->currentLoad < 0)
            v->currentLoad = 0;

        v->location = current;
        totalTravelCost = newTotalTravelCost;
        currentTime = newCurrentTime;

        // Update traffic according to new simulation time
        updateTrafficByTime();

        // Step 5: Display delivery summary

        cout << "Deliveries completed: " << deliveredNow << "\n";
        cout << "Travel cost for this run: " << runCost << "\n";
        cout << "Vehicle's new location: " << v->location << "\n";
        cout << "Vehicle's remaining load: " << v->currentLoad << "\n";
    }
    catch (const overflow_error& e) {
        cout << "\nDelivery calculation error: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "\nError completing deliveries: " << e.what() << endl;
    }
}

// 5. Process queued events

void processEvents() {
    try {
        if (eventQueue.count == 0) {
            cout << "There are no events to process.\n";
            return;
        }

        Event e;

        // Step 1: Process events from the queue

        while (dequeueEvent(e)) {
            try {
                if (e.type == 1) {
                    blockRoad(e.first, e.second);
                }
                else if (e.type == 2) {
                    increaseTraffic(e.first, e.second, e.value);
                }
                else if (e.type == 3) {
                    if (e.first <= 0) {
                        cout << "Invalid vehicle ID for breakdown event.\n";
                        continue;
                    }

                    handleBreakdown(e.first);
                }
                else if (e.type == 4) {
                    Package* p = findPackage(e.first);

                    if (e.first <= 0 || p == NULL ||
                        p->status == 2 || p->status == 3 ||
                        e.value < 1 || e.value > 4) {

                        cout << "Priority change could not be applied.\n";
                    }
                    else {
                        if (p->status == 1) {
                            Vehicle* v = findVehicle(p->vehicleID);

                            if (v != NULL) {
                                v->currentLoad -= p->weight;

                                if (v->currentLoad < 0)
                                    v->currentLoad = 0;
                            }

                            p->status = 0;
                            p->vehicleID = -1;
                        }

                        p->priority = e.value;

                        cout << "Priority updated for package "
                             << p->id << ".\n";
                    }
                }
                else {
                    cout << "Unknown event type.\n";
                }
            }
            catch (const exception& e) {
                cout << "Error processing event: " << e.what() << endl;
            }
        }

        // Step 2: Recheck previously assigned packages

        Package* p = packageHead;

        while (p != NULL) {
            if (p->status == 1) {
                Vehicle* v = findVehicle(p->vehicleID);

                int path[MAX_LOCATIONS], count = 0;
                int distance = INF;

                if (p->destination < 0 ||
                    p->destination >= MAX_LOCATIONS) {
                    cout << "Invalid destination for package "
                         << p->id << ".\n";
                }
                else if (v != NULL && v->available) {
                    distance = shortestPath(
                        v->location,
                        p->destination,
                        path,
                        count
                    );
                }

                if (distance == INF) {
                    if (v != NULL) {
                        v->currentLoad -= p->weight;

                        if (v->currentLoad < 0)
                            v->currentLoad = 0;
                    }

                    cout << "Package " << p->id
                         << " was unassigned because its destination is no longer reachable.\n";

                    p->status = 0;
                    p->vehicleID = -1;
                }
            }

            p = p->next;
        }

        // Step 3: Reassign pending packages

        cout << "Events processed. Rechecking pending package assignments...\n";

        assignPendingPackages();
    }
    catch (const overflow_error& e) {
        cout << "\nEvent processing error: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "\nUnexpected error while processing events: "
             << e.what() << endl;
    }
}