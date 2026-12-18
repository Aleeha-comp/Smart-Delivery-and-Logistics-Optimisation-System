#include <iostream>
#include "project.h"

using namespace std;

int currentTime = 0;

int main(){
    initializeRoads();

    // Add roads
    addRoad(0, 1, 4);
    addRoad(0, 2, 7);
    addRoad(1, 2, 2);
    addRoad(1, 3, 5);
    addRoad(2, 3, 3);
    addRoad(2, 4, 6);
    addRoad(3, 4, 2);
    addRoad(3, 5, 7);
    addRoad(4, 5, 3);

    // Display network
    displayRoads();

    // Test shortest path
    int path[MAX_LOCATIONS];
    int pathCount = 0;

    int cost = shortestPath(0, 5, path, pathCount);

    cout << "\nShortest Path: ";

    for (int i = 0; i < pathCount; i++){
        cout << path[i];

        if (i < pathCount - 1){
            cout << " -> ";
        }
    }

    cout << "\nTotal Cost: " << cost << endl;

    return 0;
}