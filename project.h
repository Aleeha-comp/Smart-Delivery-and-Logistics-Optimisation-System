#ifndef PROJECT_H
#define PROJECT_H

#include <string>
using namespace std;

const int MAX_LOCATIONS = 10;
const int MAX_EVENTS = 50;
const int INF = 1000000;

const int LOW_TRAFFIC = 0;
const int MEDIUM_TRAFFIC = 1;
const int HIGH_TRAFFIC = 2;

extern string locationNames[MAX_LOCATIONS];
extern int traffic[MAX_LOCATIONS][MAX_LOCATIONS];

struct Package {
    int id;
    int destination;
    float weight;
    int priority;
    int deadline;
    int arrivalTime;
    int status;          // 0 = Pending, 1 = Assigned, 2 = Delivered, 3 = Cancelled
    int vehicleID;
    Package* next;
};

struct Vehicle {
    int id;
    float capacity;
    float currentLoad;
    int location;
    bool available;
    Vehicle* next;
};

struct PriorityNode {
    int packageID;
    int priority;
    int deadline;
    PriorityNode* next;
};

struct Event {
    int type;       // 1 = Block road, 2 = Increase traffic, 3 = Vehicle breakdown, 4 = Change priority
    int first;
    int second;
    int value;
};

struct EventQueue {
    Event items[MAX_EVENTS];
    int front;
    int rear;
    int count;
};

extern Package* packageHead;
extern Vehicle* vehicleHead;
extern PriorityNode* priorityHead;
extern EventQueue eventQueue;
extern int road[MAX_LOCATIONS][MAX_LOCATIONS];
extern int blockedRoadCost[MAX_LOCATIONS][MAX_LOCATIONS];
extern int currentTime;
extern int totalTravelCost;
extern int deliveredCount;
extern int delayedCount;

void initializeSystem();
void addSampleData();

bool addPackage(int id, int destination, float weight, int priority, int deadline, int arrivalTime);
Package* findPackage(int id);
void displayPackages();
void displayPendingPackages();
void displayPackageDetails(int id);
void insertPriority(int packageID, int priority, int deadline);
int removeHighestPriority();
void displayPriorityQueue();
void clearPackageData();
void updatePackagePriority(int packageID, int newPriority);

void removePriorityByID(int packageID, bool showMessage = true);

bool addVehicle(int id, float capacity, int location);
Vehicle* findVehicle(int id);

float calculateVehicleUtilization(int id);

void displayVehicles();
void displayVehicleDetails(int id);
void displayVehiclePackages(int vehicleID);

bool changeVehicleAvailability(int id, bool newAvailability);
bool removeVehicle(int id);
bool updateVehicle(int id, float newCapacity, int newLocation);

void assignPendingPackages();
void assignOnePackage(Package* p);
void handleBreakdown(int vehicleID);
void cancelPackage(int packageID);
void displayFleetSummary();
void clearVehicles();

void initializeRoads();
bool addRoad(int a, int b, int cost);
bool blockRoad(int a, int b);
bool reopenRoad(int a, int b);
bool increaseTraffic(int a, int b, int extraCost);
void displayRoads();
int shortestPath(int start, int finish, int path[], int& pathCount);
void analyzeRoute(int start, int finish);
void findAlternativeRoute(int start, int finish);
void compareStrategies(int vehicleID);
bool isValidLocation(int location);
bool updateRoadCost(int a, int b, int newCost);
int getRoadCost(int a, int b);

void initializeLocationNames();
bool setLocationName(int location, string name);
string getLocationName(int location);
void displayPath(int path[], int pathCount);
bool setTrafficCondition(int a, int b, int level);
int getTrafficCondition(int a, int b);
int getEffectiveRoadCost(int a, int b);
void updateTrafficByTime();

bool enqueueEvent(int type, int first, int second, int value);
bool dequeueEvent(Event& e);
void displayRoute(int vehicleID, bool optimized);
void completeDeliveries(int vehicleID);
void processEvents();

int readInteger(const char message[]);
float readFloat(const char message[]);

#endif
