#include <iostream>
using namespace std;
#include "project.h"

int road[MAX_LOCATIONS][MAX_LOCATIONS];

void initializeRoads() {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        for (int j = 0; j < MAX_LOCATIONS; j++) {
            road[i][j] = (i == j) ? 0 : INF;
        }
    }
}

bool addRoad(int a, int b, int cost) {
    if (a < 0 || a >= MAX_LOCATIONS || b < 0 || b >= MAX_LOCATIONS ||
        a == b || cost <= 0) {
        cout << "Invalid road information.\n";
        return false;
    }
    road[a][b] = cost;
    road[b][a] = cost;
    return true;
}

bool blockRoad(int a, int b) {
    if (a < 0 || a >= MAX_LOCATIONS || b < 0 || b >= MAX_LOCATIONS ||
        a == b || road[a][b] == INF) {
        cout << "Cannot block this road. Check its endpoints and whether it exists.\n";
        return false;
    }
    road[a][b] = INF;
    road[b][a] = INF;
    cout << "Road blocked successfully.\n";
    return true;
}

bool increaseTraffic(int a, int b, int extraCost) {
    if (a < 0 || a >= MAX_LOCATIONS || b < 0 || b >= MAX_LOCATIONS ||
        a == b || road[a][b] == INF || extraCost <= 0) {
        cout << "Traffic update is invalid or the road does not exist.\n";
        return false;
    }
    road[a][b] += extraCost;
    road[b][a] += extraCost;
    cout << "Traffic cost increased.\n";
    return true;
}

void displayRoads() {
    cout << "\nAvailable roads (blocked roads are not displayed):\n";
    bool found = false;
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        for (int j = i + 1; j < MAX_LOCATIONS; j++) {
            if (road[i][j] != INF) {
                cout << i << " <-> " << j << " : cost " << road[i][j] << "\n";
                found = true;
            }
        }
    }
    if (!found) cout << "No roads are currently available.\n";
}

int shortestPath(int start, int finish, int path[], int& pathCount) {
    pathCount = 0;
    if (start < 0 || start >= MAX_LOCATIONS ||
        finish < 0 || finish >= MAX_LOCATIONS) return INF;

    int distance[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];
    bool visited[MAX_LOCATIONS];

    for (int i = 0; i < MAX_LOCATIONS; i++) {
        distance[i] = INF;
        previous[i] = -1;
        visited[i] = false;
    }
    distance[start] = 0;

    for (int step = 0; step < MAX_LOCATIONS; step++) {
        int current = -1;
        int smallest = INF;

        for (int i = 0; i < MAX_LOCATIONS; i++) {
            if (!visited[i] && distance[i] < smallest) {
                smallest = distance[i];
                current = i;
            }
        }

        if (current == -1) break;
        visited[current] = true;

        for (int next = 0; next < MAX_LOCATIONS; next++) {
            if (road[current][next] != INF && !visited[next] &&
                distance[current] + road[current][next] < distance[next]) {
                distance[next] = distance[current] + road[current][next];
                previous[next] = current;
            }
        }
    }

    if (distance[finish] == INF) return INF;

    int reversePath[MAX_LOCATIONS];
    int count = 0;
    int current = finish;

    while (current != -1 && count < MAX_LOCATIONS) {
        reversePath[count] = current;
        count++;
        current = previous[current];
    }

    for (int i = count - 1; i >= 0; i--) {
        path[pathCount] = reversePath[i];
        pathCount++;
    }

    return distance[finish];
}

void compareStrategies(int vehicleID) {
    Vehicle* v = findVehicle(vehicleID);
    if (v == NULL) {
        cout << "Vehicle not found.\n";
        return;
    }

    int optimizedCost = 0;
    int baselineCost = 0;
    int optimizedLocation = v->location;
    int baselineLocation = v->location;
    int optimizedCount = 0;
    int baselineCount = 0;

    // Proposed strategy: repeatedly select the nearest reachable assigned destination.
    bool done[MAX_LOCATIONS] = {false};
    for (int step = 0; step < MAX_LOCATIONS; step++) {
        int bestDestination = -1;
        int bestDistance = INF;

        Package* p = packageHead;
        while (p != NULL) {
            if (p->status == 1 && p->vehicleID == vehicleID &&
                !done[p->destination]) {
                int path[MAX_LOCATIONS], count = 0;
                int d = shortestPath(optimizedLocation, p->destination, path, count);
                if (d < bestDistance) {
                    bestDistance = d;
                    bestDestination = p->destination;
                }
            }
            p = p->next;
        }

        if (bestDestination == -1) break;
        done[bestDestination] = true;
        optimizedCost += bestDistance;
        optimizedLocation = bestDestination;
        optimizedCount++;
    }

    // Baseline strategy: visit assigned destinations in package-list order.
    Package* p = packageHead;
    bool baselineDone[MAX_LOCATIONS] = {false};
    while (p != NULL) {
        if (p->status == 1 && p->vehicleID == vehicleID &&
            !baselineDone[p->destination]) {
            int path[MAX_LOCATIONS], count = 0;
            int d = shortestPath(baselineLocation, p->destination, path, count);
            if (d != INF) {
                baselineCost += d;
                baselineLocation = p->destination;
                baselineDone[p->destination] = true;
                baselineCount++;
            }
        }
        p = p->next;
    }

    cout << "\nStrategy comparison for vehicle " << vehicleID << ":\n";
    cout << "Nearest-destination strategy cost: " << optimizedCost
         << " | Destinations reached: " << optimizedCount << "\n";
    cout << "Package-list-order baseline cost: " << baselineCost
         << " | Destinations reached: " << baselineCount << "\n";
    cout << "Note: this compares route ordering for the same assigned packages.\n";
}
