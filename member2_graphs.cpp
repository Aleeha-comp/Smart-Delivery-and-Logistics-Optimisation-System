#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "project.h"

using namespace std;

int road[MAX_LOCATIONS][MAX_LOCATIONS];
string locationNames[MAX_LOCATIONS];
int traffic[MAX_LOCATIONS][MAX_LOCATIONS];
int blockedRoadCost[MAX_LOCATIONS][MAX_LOCATIONS];

// VALIDATE LOCATION
bool isValidLocation(int location){
    return location >= 0 && location < MAX_LOCATIONS;
}

// INITIALIZE ROAD NETWORK
void initializeRoads(){
    for (int i = 0; i < MAX_LOCATIONS; i++){
        for (int j = 0; j < MAX_LOCATIONS; j++){
            if (i == j){
                road[i][j] = 0;
            }

            else{
                road[i][j] = INF;
            }
            
            blockedRoadCost[i][j] = INF;
            traffic[i][j] = LOW_TRAFFIC;
        }
    }

    initializeLocationNames();
}

// ADD ROAD
bool addRoad(int a, int b, int cost){
    if (!isValidLocation(a) || !isValidLocation(b) || a == b || cost <= 0 ||
    cost >= INF){
        cout << "Invalid road information.\n";
        return false;
    }

    if (road[a][b] != INF){
        cout << "Road already exists. Use updateRoadCost().\n";
        return false;
    }

    road[a][b] = cost;
    road[b][a] = cost;

    cout << "Road added successfully.\n";
    return true;
}

// UPDATE ROAD COST
bool updateRoadCost(int a, int b, int newCost){
    if (!isValidLocation(a) || !isValidLocation(b) || a == b || 
    newCost <= 0 || newCost >= INF){
        cout << "Invalid road information.\n";
        return false;
    }

    if (road[a][b] == INF) {

        if (blockedRoadCost[a][b] != INF) {
            blockedRoadCost[a][b] = newCost;
            blockedRoadCost[b][a] = newCost;

            cout << "Blocked road cost updated.\n";
            return true;
        }
    }

    cout << "Road does not exist.\n";
    return false;
}

// GET ROAD COST
int getRoadCost(int a, int b){
    if (!isValidLocation(a) || !isValidLocation(b)){
        return INF;
    }

    return road[a][b];
}

// BLOCK ROAD
bool blockRoad(int a, int b){

    if (!isValidLocation(a) || !isValidLocation(b) ||
        a == b || road[a][b] == INF){

        cout << "Invalid road or road does not exist.\n";
        return false;
    }

    blockedRoadCost[a][b] = road[a][b];
    blockedRoadCost[b][a] = road[b][a];

    road[a][b] = INF;
    road[b][a] = INF;

    cout << "Road blocked successfully.\n";
    return true;
}

// REOPEN ROADS
bool reopenRoad(int a, int b){
    if (!isValidLocation(a) || !isValidLocation(b) || a == b){
        cout << "Invalid location information.\n";
        return false;
    }

    if (road[a][b] != INF || blockedRoadCost[a][b] == INF){
        cout << "Road is not blocked or does not exist.\n";
        return false;
    }

    road[a][b] = blockedRoadCost[a][b];
    road[b][a] = blockedRoadCost[b][a];

    blockedRoadCost[a][b] = INF;
    blockedRoadCost[b][a] = INF;

    cout << "Road reopened successfully.\n";
    return true;
}

// INCREASE TRAFFIC COST
bool increaseTraffic(int a, int b, int extraCost){
    if (!isValidLocation(a) || !isValidLocation(b) ||
        a == b || extraCost <= 0){
        cout << "Invalid traffic information.\n";
        return false;
    }

    if (road[a][b] == INF){
        cout << "Road does not exist or is blocked.\n";
        return false;
    }

    int currentCost = getEffectiveRoadCost(a, b);

    if (currentCost >= INF - extraCost){
        cout << "Traffic cost is too large.\n";
        return false;
    }

    int newTrafficCost = currentCost + extraCost - road[a][b];

    if (newTrafficCost <= 0){
        setTrafficCondition(a, b, LOW_TRAFFIC);
    }

    else if (newTrafficCost <= 3){
        setTrafficCondition(a, b, MEDIUM_TRAFFIC);
    }

    else{
        setTrafficCondition(a, b, HIGH_TRAFFIC);
    }

    cout << "Traffic condition updated successfully.\n";
    return true;
}

// SET TRAFFIC CONDITION
bool setTrafficCondition(int a, int b, int level){
    if (!isValidLocation(a) || !isValidLocation(b) ||
    a == b || level < LOW_TRAFFIC || level > HIGH_TRAFFIC){

        cout << "Invalid traffic information.\n";
        return false;
    }

    if (road[a][b] == INF){
        cout << "Road does not exist or is blocked.\n";
        return false;
    }

    traffic[a][b] = level;
    traffic[b][a] = level;

    cout << "Traffic condition updated successfully.\n";
    return true;
}

// GET TRAFFIC CONDITION
int getTrafficCondition(int a, int b){
    if (!isValidLocation(a) || !isValidLocation(b)){
        return -1;
    }

    if (road[a][b] == INF){
        return -1;
    }

    return traffic[a][b];
}

// GET EFFECTIVE ROAD COST
int getEffectiveRoadCost(int a, int b){
    if (!isValidLocation(a) || !isValidLocation(b)){
        return INF;
    }

    if (road[a][b] == INF){
        return INF;
    }

    int extraCost = 0;

    if (traffic[a][b] == MEDIUM_TRAFFIC){
        extraCost = 3;
    }
    else if (traffic[a][b] == HIGH_TRAFFIC){
        extraCost = 7;
    }

    return road[a][b] + extraCost;
}

// DISPLAY ROAD NETWORK
void displayRoads(){
    bool found = false;

    cout << "\n========== ROAD NETWORK ==========\n";
    for (int i = 0; i < MAX_LOCATIONS; i++){
        for (int j = i + 1; j < MAX_LOCATIONS; j++){

            if (road[i][j] != INF){
                cout << locationNames[i] << " <-> "
                     << locationNames[j]
                     << " | Base Cost: " << road[i][j]
                     << " | Effective Cost: "
                     << getEffectiveRoadCost(i, j);

                if (traffic[i][j] == LOW_TRAFFIC){
                    cout << " | Traffic: Low";
                }

                else if (traffic[i][j] == MEDIUM_TRAFFIC){
                    cout << " | Traffic: Medium";
                }

                else{
                    cout << " | Traffic: High";
                }

                cout << endl;
                found = true;
            }
        }
    }

    if (!found){
        cout << "No roads available.\n";
    }
}

// DIJKSTRA SHORTEST PATH
int shortestPath(int start, int finish, int path[], int& pathCount){
    pathCount = 0;

    if (!isValidLocation(start) || !isValidLocation(finish)){
        return INF;
    }

    int distance[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];
    bool visited[MAX_LOCATIONS] = {false};

    // Initialize arrays
    for (int i = 0; i < MAX_LOCATIONS; i++){
        distance[i] = INF;
        previous[i] = -1;
    }

    distance[start] = 0;

    // Dijkstra algorithm
    for (int step = 0; step < MAX_LOCATIONS; step++){
        int current = -1;
        int smallest = INF;

        // Find nearest unvisited location
        for (int i = 0; i < MAX_LOCATIONS; i++){
            if (!visited[i] && distance[i] < smallest){
                smallest = distance[i];
                current = i;
            }
        }

        if (current == -1){
            break;
        }

        visited[current] = true;

        if (current == finish){
            break;
        }

        // Check neighboring locations
        for (int next = 0; next < MAX_LOCATIONS; next++){
            if (!visited[next] && road[current][next] != INF){
                int effectiveCost = getEffectiveRoadCost(current, next);
                
                if (effectiveCost < INF && distance[current] <= INF - effectiveCost) {
                    int newDistance = distance[current] + effectiveCost;

                    if (newDistance < distance[next]) {
                        distance[next] = newDistance;
                        previous[next] = current;
                    }
                }
            }
        }
    }

    // No route exists
    if (distance[finish] == INF){
        return INF;
    }

    // Reconstruct path
    int reversePath[MAX_LOCATIONS];
    int count = 0;

    int current = finish;

    while (current != -1){
        reversePath[count] = current;
        count++;
        current = previous[current];
    }

    // Reverse the path
    for (int i = count - 1; i >= 0; i--){
        path[pathCount] = reversePath[i];
        pathCount++;
    }

    return distance[finish];
}

// COMPARE ROUTE STRATEGIES
void compareStrategies(int vehicleID){
    Vehicle* v = findVehicle(vehicleID);

    if (v == NULL){
        cout << "Vehicle not found.\n";
        return;
    }

    int optimizedCost = 0;
    int baselineCost = 0;

    int optimizedLocation = v->location;
    int baselineLocation = v->location;

    int optimizedCount = 0;
    int baselineCount = 0;

    int optimizedUnreachable = 0;
    int baselineUnreachable = 0;

    bool optimizedDone[MAX_LOCATIONS] = {false};
    bool baselineDone[MAX_LOCATIONS] = {false};

    cout << "\nOptimized Delivery Sequence:\n";
    cout << getLocationName(optimizedLocation);

    // OPTIMIZED STRATEGY (Nearest destination first)
    for (int step = 0; step < MAX_LOCATIONS; step++){
        int bestDestination = -1;
        int bestDistance = INF;

        Package* p = packageHead;

        while (p != NULL){
            if (p->status == 1 && p->vehicleID == vehicleID &&
                isValidLocation(p->destination) && !optimizedDone[p->destination])
            {
                int path[MAX_LOCATIONS];
                int count = 0;

                int d = shortestPath(optimizedLocation,p->destination,path,count);

                if (d < bestDistance){
                    bestDistance = d;
                    bestDestination = p->destination;
                }
            }

            p = p->next;
        }

        if (bestDestination == -1){
            break;
        }

        optimizedDone[bestDestination] = true;

        optimizedCost += bestDistance;
        optimizedLocation = bestDestination;

        cout << " -> " << getLocationName(bestDestination);
        optimizedCount++;
    }

    // Count unreachable destinations
    Package* p = packageHead;

    while (p != NULL){
        if (p->status == 1 && p->vehicleID == vehicleID &&
            isValidLocation(p->destination) && !optimizedDone[p->destination])
        {
            optimizedUnreachable++;
            optimizedDone[p->destination] = true;
        }

        p = p->next;
    }

    // BASELINE STRATEGY (Package-list order)
    p = packageHead;

    cout << "\n\nBaseline Delivery Sequence:\n";
    cout << getLocationName(baselineLocation);

    while (p != NULL){
        if (p->status == 1 && p->vehicleID == vehicleID &&
            isValidLocation(p->destination) && !baselineDone[p->destination])
        {
            baselineDone[p->destination] = true;

            int path[MAX_LOCATIONS];
            int count = 0;

            int d = shortestPath(baselineLocation,p->destination,path,count);

            if (d != INF){
                cout << " -> " << getLocationName(p->destination);
                baselineCost += d;
                baselineLocation = p->destination;
                baselineCount++;
            }

            else{
                baselineUnreachable++;
            }
        }

        p = p->next;
    }

    // DISPLAY RESULTS
    cout << "\n========== ROUTE ANALYSIS ==========\n";

    cout << "\nVehicle ID: " << vehicleID << "\n";

    cout << "\nOptimized Strategy:\n";
    cout << "Destinations: " << optimizedCount << "\n";
    cout << "Total Travel Cost: " << optimizedCost << "\n";
    cout << "Unreachable Destinations: " << optimizedUnreachable << "\n";

    cout << "\nBaseline Strategy:\n";
    cout << "Destinations: " << baselineCount << "\n";
    cout << "Total Travel Cost: " << baselineCost << "\n";
    cout << "Unreachable Destinations: " << baselineUnreachable << "\n";

    // PERFORMANCE COMPARISON
    cout << "\n========== PERFORMANCE ==========\n";
    if (baselineCost > 0){
        float improvement = ((baselineCost - optimizedCost) * 100.0f) / baselineCost;
        cout << "Cost Improvement: " << improvement << "%\n";
    }

    else{
        cout << "No baseline travel cost available.\n";
    }

    cout << "\nNote: Nearest destination is a greedy heuristic.\n";
}

// SAFE ADDITION
int safeAdd(int a, int b) {
    if (a < 0 || b < 0 || a >= INF || b >= INF ||a > INF - b) {
        throw overflow_error("Travel cost exceeds the allowed limit.");
    }

    return a + b;
}

// Initialize default location names
void initializeLocationNames(){
    for (int i = 0; i < MAX_LOCATIONS; i++){
        locationNames[i] = "Location " + to_string(i);
    }
}

// Set a location name
bool setLocationName(int location, string name){
    if (!isValidLocation(location) || name.empty()){
        cout << "Invalid location or name.\n";
        return false;
    }

    locationNames[location] = name;

    cout << "Location name updated successfully.\n";
    return true;
}

// Get a location name
string getLocationName(int location){
    if (!isValidLocation(location)){
        return "Invalid Location";
    }

    return locationNames[location];
}

void displayPath(int path[], int pathCount){
    if (pathCount == 0){
        cout << "No route available.";
        return;
    }

    for (int i = 0; i < pathCount; i++){
        cout << getLocationName(path[i]);

        if (i < pathCount - 1){
            cout << " -> ";
        }
    }
}

// FIND ALTERNATIVE ROUTE
void findAlternativeRoute(int start, int finish){

    cout << "\n========== ALTERNATIVE ROUTE ANALYSIS ==========\n";
    if (!isValidLocation(start) || !isValidLocation(finish)){
        cout << "Invalid starting or destination location.\n";
        return;
    }

    int path[MAX_LOCATIONS];
    int pathCount = 0;

    // Find the best available route
    int cost = shortestPath(start, finish, path, pathCount);

    if (cost == INF){
        cout << "No alternative route available.\n";
        return;
    }

    cout << "Starting Location: " << getLocationName(start) << endl;
    cout << "Destination: " << getLocationName(finish) << endl;

    cout << "Alternative Route: ";
    displayPath(path, pathCount);

    cout << "\nTotal Travel Cost: " << cost << endl;
}

// AUTOMATIC TRAFFIC SIMULATION
void updateTrafficByTime(){
    int newTrafficLevel;

    // Determine traffic according to simulation time
    if (currentTime <= 10){
        newTrafficLevel = LOW_TRAFFIC;
    }

    else if (currentTime <= 20){
        newTrafficLevel = MEDIUM_TRAFFIC;
    }

    else if (currentTime <= 30){
        newTrafficLevel = HIGH_TRAFFIC;
    }

    else{
        newTrafficLevel = LOW_TRAFFIC;
    }

    cout << "\n========== AUTOMATIC TRAFFIC UPDATE ==========\n";
    cout << "Current Simulation Time: " << currentTime << endl;

    bool updated = false;

    // Check all existing roads
    for (int i = 0; i < MAX_LOCATIONS; i++){
        for (int j = i + 1; j < MAX_LOCATIONS; j++){

            if (road[i][j] != INF && traffic[i][j] != newTrafficLevel){
                setTrafficCondition(i, j, newTrafficLevel);
                updated = true;
            }
        }
    }

    if (newTrafficLevel == LOW_TRAFFIC){
        cout << "Traffic Level: LOW\n";
    }

    else if (newTrafficLevel == MEDIUM_TRAFFIC){
        cout << "Traffic Level: MEDIUM\n";
    }

    else{
        cout << "Traffic Level: HIGH\n";
    }

    if (!updated){
        cout << "No traffic changes required.\n";
    }
}

// ROUTE ANALYTICS
void analyzeRoute(int start, int finish){
    cout << "\n========== ROUTE ANALYTICS ==========\n";

    if (!isValidLocation(start) || !isValidLocation(finish)){
        cout << "Invalid location information.\n";
        return;
    }

    int path[MAX_LOCATIONS];
    int pathCount = 0;

    // Find shortest route
    int effectiveCost = shortestPath(start, finish, path, pathCount);

    if (effectiveCost == INF){
        cout << "No route available for analysis.\n";
        return;
    }

    int baseCost = 0;
    int trafficCost = 0;

    // Calculate route statistics
    for (int i = 0; i < pathCount - 1; i++){
        int a = path[i];
        int b = path[i + 1];

        baseCost += road[a][b];
        trafficCost += getEffectiveRoadCost(a, b) - road[a][b];
    }

    int roadSegments = pathCount - 1;

    cout << "\nStarting Location: " << getLocationName(start);
    cout << "\nDestination: " << getLocationName(finish);

    cout << "\nComplete Route: ";
    displayPath(path, pathCount);

    cout << "\n\nTotal Road Segments: " << roadSegments;
    cout << "\nBase Travel Cost: " << baseCost;
    cout << "\nTraffic Overhead: " << trafficCost;
    cout << "\nEffective Travel Cost: " << effectiveCost;

    if (roadSegments > 0){
        float averageCost = (float)effectiveCost / roadSegments;
        cout << "\nAverage Cost Per Road: " << averageCost;
    }

    else{
        cout << "\nAverage Cost Per Road: 0";
    }

    cout << "\n";
}