#include <iostream>
using namespace std;
#include "project.h"

EventQueue eventQueue;

bool enqueueEvent(int type, int first, int second, int value) {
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

bool dequeueEvent(Event& e) {
    if (eventQueue.count == 0) return false;

    e = eventQueue.items[eventQueue.front];
    eventQueue.front = (eventQueue.front + 1) % MAX_EVENTS;
    eventQueue.count--;
    return true;
}

void displayRoute(int vehicleID, bool optimized) {
    Vehicle* v = findVehicle(vehicleID);
    if (v == NULL) {
        cout << "Vehicle not found.\n";
        return;
    }

    int current = v->location;
    int totalCost = 0;
    bool visited[MAX_LOCATIONS] = {false};
    bool foundAny = false;

    cout << (optimized ? "\nProposed nearest-destination route: " :
                         "\nBaseline package-list route: ");

    if (!optimized) {
        Package* p = packageHead;
        while (p != NULL) {
            if (p->status == 1 && p->vehicleID == vehicleID &&
                !visited[p->destination]) {
                int path[MAX_LOCATIONS], count = 0;
                int d = shortestPath(current, p->destination, path, count);
                if (d != INF) {
                    for (int i = 0; i < count; i++) {
                        if (i == 0 && foundAny) continue;
                        cout << path[i];
                        if (i < count - 1) cout << " -> ";
                    }
                    totalCost += d;
                    current = p->destination;
                    visited[p->destination] = true;
                    foundAny = true;
                }
            }
            p = p->next;
        }
    } else {
        for (int step = 0; step < MAX_LOCATIONS; step++) {
            int best = -1;
            int bestDistance = INF;
            Package* p = packageHead;

            while (p != NULL) {
                if (p->status == 1 && p->vehicleID == vehicleID &&
                    !visited[p->destination]) {
                    int path[MAX_LOCATIONS], count = 0;
                    int d = shortestPath(current, p->destination, path, count);
                    if (d < bestDistance) {
                        bestDistance = d;
                        best = p->destination;
                    }
                }
                p = p->next;
            }

            if (best == -1) break;

            int path[MAX_LOCATIONS], count = 0;
            shortestPath(current, best, path, count);
            for (int i = 0; i < count; i++) {
                if (i == 0 && foundAny) continue;
                cout << path[i];
                if (i < count - 1) cout << " -> ";
            }
            totalCost += bestDistance;
            current = best;
            visited[best] = true;
            foundAny = true;
        }
    }

    if (!foundAny) cout << "No assigned destinations.";
    cout << "\nEstimated travel cost: " << totalCost << "\n";
}

void completeDeliveries(int vehicleID) {
    Vehicle* v = findVehicle(vehicleID);
    if (v == NULL) {
        cout << "Vehicle not found.\n";
        return;
    }
    if (!v->available) {
        cout << "This vehicle is unavailable and cannot complete deliveries.\n";
        return;
    }

    int deliveredNow = 0;
    int current = v->location;
    int runCost = 0;
    bool visited[MAX_LOCATIONS] = {false};

    for (int step = 0; step < MAX_LOCATIONS; step++) {
        int best = -1;
        int bestDistance = INF;

        Package* p = packageHead;
        while (p != NULL) {
            if (p->status == 1 && p->vehicleID == vehicleID &&
                !visited[p->destination]) {
                int path[MAX_LOCATIONS], count = 0;
                int d = shortestPath(current, p->destination, path, count);
                if (d < bestDistance) {
                    bestDistance = d;
                    best = p->destination;
                }
            }
            p = p->next;
        }

        if (best == -1) break;

        int path[MAX_LOCATIONS], count = 0;
        shortestPath(current, best, path, count);
        runCost += bestDistance;
        current = best;
        visited[best] = true;

        p = packageHead;
        while (p != NULL) {
            if (p->status == 1 && p->vehicleID == vehicleID &&
                p->destination == best) {
                p->status = 2;
                p->vehicleID = -1;
                v->currentLoad -= p->weight;
                deliveredNow++;
                deliveredCount++;
                if (currentTime + runCost > p->deadline) {
                    delayedCount++;
                    cout << "Package " << p->id << " delivered late.\n";
                } else {
                    cout << "Package " << p->id << " delivered on time.\n";
                }
            }
            p = p->next;
        }
    }

    if (v->currentLoad < 0) v->currentLoad = 0;
    v->location = current;
    totalTravelCost += runCost;
    currentTime += runCost;

    cout << "Deliveries completed: " << deliveredNow << "\n";
    cout << "Travel cost for this run: " << runCost << "\n";
    cout << "Vehicle's new location: " << v->location << "\n";
    cout << "Vehicle's remaining load: " << v->currentLoad << "\n";
}

void processEvents() {
    if (eventQueue.count == 0) {
        cout << "There are no events to process.\n";
        return;
    }

    Event e;
    while (dequeueEvent(e)) {
        if (e.type == 1) {
            blockRoad(e.first, e.second);
        } else if (e.type == 2) {
            increaseTraffic(e.first, e.second, e.value);
        } else if (e.type == 3) {
            handleBreakdown(e.first);
        } else if (e.type == 4) {
            Package* p = findPackage(e.first);
            if (p == NULL || p->status == 2 || p->status == 3 ||
                e.value < 1 || e.value > 4) {
                cout << "Priority change could not be applied.\n";
            } else {
                if (p->status == 1) {
                    Vehicle* v = findVehicle(p->vehicleID);
                    if (v != NULL) {
                        v->currentLoad -= p->weight;
                        if (v->currentLoad < 0) v->currentLoad = 0;
                    }
                    p->status = 0;
                    p->vehicleID = -1;
                }
                p->priority = e.value;
                cout << "Priority updated for package " << p->id << ".\n";
            }
        }
    }

    // Check packages that were already assigned before the road changes.
    // If a destination is no longer reachable, return that package to pending.
    Package* p = packageHead;
    while (p != NULL) {
        if (p->status == 1) {
            Vehicle* v = findVehicle(p->vehicleID);
            int path[MAX_LOCATIONS], count = 0;
            int distance = INF;

            if (v != NULL && v->available) {
                distance = shortestPath(v->location, p->destination, path, count);
            }

            if (distance == INF) {
                if (v != NULL) {
                    v->currentLoad -= p->weight;
                    if (v->currentLoad < 0) v->currentLoad = 0;
                }
                cout << "Package " << p->id
                     << " was unassigned because its destination is no longer reachable.\n";
                p->status = 0;
                p->vehicleID = -1;
            }
        }
        p = p->next;
    }

    cout << "Events processed. Rechecking pending package assignments...\n";
    assignPendingPackages();
}
