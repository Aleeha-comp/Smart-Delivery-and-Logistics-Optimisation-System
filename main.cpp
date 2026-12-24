#include <fstream>
#include <iostream>
#include <limits>
#include <cmath>
#include <climits>
#include <string>
#include "project.h"
#include "FileManager.h"

using namespace std;

// ============================================================
// GLOBAL SIMULATION DATA
// ============================================================

int currentTime = 0;
int totalTravelCost = 0;
int deliveredCount = 0;
int delayedCount = 0;

// ============================================================
// INPUT HELPERS
// ============================================================

int readInteger(const char message[])
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            return value;
        }

        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float readFloat(const char message[])
{
    float value;

    while (true)
    {
        cout << message;

        if (cin >> value && isfinite(value))
        {
            return value;
        }

        cout << "Invalid input. Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const char message[])
{
    string value;

    cout << message;
    getline(cin >> ws, value);

    return value;
}

bool readYesNo(const char message[])
{
    char answer;

    while (true)
    {
        cout << message;
        cin >> answer;

        if (answer == 'y' || answer == 'Y')
            return true;

        if (answer == 'n' || answer == 'N')
            return false;

        cout << "Please enter Y or N.\n";
    }
}

// ============================================================
// SYSTEM INITIALIZATION
// ============================================================

void initializeSystem()
{
    initializeRoads();

    eventQueue.front = 0;
    eventQueue.rear = 0;
    eventQueue.count = 0;

    currentTime = 0;
    totalTravelCost = 0;
    deliveredCount = 0;
    delayedCount = 0;
}

// Optional demonstration data.
// The user can instead start with an empty system and enter their own data.
void addSampleData()
{
    locationNames[0] = "Warehouse";
    locationNames[1] = "Main Market";
    locationNames[2] = "University";
    locationNames[3] = "Hospital";
    locationNames[4] = "Airport";
    locationNames[5] = "Shopping Mall";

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

     

    enqueueEvent(1, 1, 2, 0);  // Block road
    enqueueEvent(2, 2, 3, 5);  // Increase traffic
    enqueueEvent(3, 102, 0, 0); // Vehicle breakdown
    enqueueEvent(4, 3, 0, 4);  // Change package priority
}


void displayLocations()
{
    cout << "\n========== LOCATION DIRECTORY ==========\n";

    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        cout << i << ". " << getLocationName(i) << "\n";
    }
}

void rebuildPriorityQueue()
{
    while (removeHighestPriority() != -1)
    {
        // Empty the old priority queue before rebuilding it.
    }

    Package* temp = packageHead;

    while (temp != NULL)
    {
        if (temp->status == 0 && temp->arrivalTime <= currentTime)
        {
            insertPriority(temp->id, temp->priority, temp->deadline);
        }

        temp = temp->next;
    }
}

// ============================================================
// PACKAGE MANAGEMENT
// MEMBER 1: LINKED LIST + PRIORITY QUEUE
// ============================================================

void addPackageMenu()
{
    displayLocations();

    int id = readInteger("\nPackage ID: ");
    int destination = readInteger("Destination location ID: ");
    float weight = readFloat("Package weight: ");
    int priority = readInteger("Priority (1 = lowest, 4 = highest): ");
    int deadline = readInteger("Delivery deadline (simulation time): ");
    int arrival = readInteger("Package arrival time: ");

    if (addPackage(id, destination, weight, priority, deadline, arrival))
    {
        cout << "Package added and will be considered after its arrival time.\n";
    }
}

void autoSave()
{
    if (saveAllData())
        cout << "Saved to Data.\n";
    else
        cerr << "SAVE FAILED. Check the Data folder and retry with option 10.\n";
}

void packageMenu()
{
    int choice;

    do
    {
        cout << "\n========== PACKAGE MANAGEMENT ==========\n";
        cout << "1. Display all packages\n";
        cout << "2. Display pending packages\n";
        cout << "3. View package details\n";
        cout << "4. Add a new package\n";
        cout << "5. Display arrived-package priority order\n";
        cout << "6. Update pending package priority\n";
        cout << "7. Cancel a package\n";
        cout << "0. Back to main menu\n";

        choice = readInteger("Choose an option: ");

        switch (choice)
        {
            case 1:
                displayPackages();
                break;

            case 2:
                displayPendingPackages();
                break;

            case 3:
            {
                int id = readInteger("Enter package ID: ");
                displayPackageDetails(id);
                break;
            }

            case 4:
                addPackageMenu();
                break;

            case 5:
                rebuildPriorityQueue();
                displayPriorityQueue();
                break;

            case 6:
            {
                int id = readInteger("Enter package ID: ");
                int priority = readInteger("New priority (1-4): ");
                updatePackagePriority(id, priority);
                break;
            }

            case 7:
            {
                int id = readInteger("Enter package ID to cancel: ");
                cancelPackage(id);
                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid package-menu option.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

// ============================================================
// VEHICLE MANAGEMENT
// MEMBER 3: VEHICLE LINKED LIST + CAPACITY MANAGEMENT
// ============================================================

void addVehicleMenu()
{
    displayLocations();

    int id = readInteger("\nVehicle ID: ");
    float capacity = readFloat("Vehicle capacity: ");
    int location = readInteger("Current location ID: ");

    addVehicle(id, capacity, location);
}

void vehicleMenu()
{
    int choice;

    do
    {
        cout << "\n========== FLEET MANAGEMENT ==========\n";
        cout << "1. Display all vehicles\n";
        cout << "2. View vehicle details\n";
        cout << "3. Add a vehicle\n";
        cout << "4. Update vehicle capacity/location\n";
        cout << "5. Change vehicle availability\n";
        cout << "6. Display packages assigned to a vehicle\n";
        cout << "7. Remove a vehicle\n";
        cout << "8. Display fleet summary\n";
        cout << "9. Display vehicle utilization\n";
        cout << "0. Back to main menu\n";

        choice = readInteger("Choose an option: ");

        switch (choice)
        {
            case 1:
                displayVehicles();
                break;

            case 2:
            {
                int id = readInteger("Enter vehicle ID: ");
                displayVehicleDetails(id);
                break;
            }

            case 3:
                addVehicleMenu();
                break;

            case 4:
            {
                displayLocations();

                int id = readInteger("Enter vehicle ID: ");
                float capacity = readFloat("Enter new capacity: ");
                int location = readInteger("Enter new location ID: ");

                updateVehicle(id, capacity, location);
                break;
            }

            case 5:
            {
                int id = readInteger("Enter vehicle ID: ");
                bool available = readYesNo("Make vehicle available? (Y/N): ");
                changeVehicleAvailability(id, available);
                break;
            }

            case 6:
            {
                int id = readInteger("Enter vehicle ID: ");
                displayVehiclePackages(id);
                break;
            }

            case 7:
            {
                int id = readInteger("Enter vehicle ID to remove: ");
                removeVehicle(id);
                break;
            }

            case 8:
                displayFleetSummary();
                break;

            case 9:
            {
                int id = readInteger("Enter vehicle ID: ");
                float utilization = calculateVehicleUtilization(id);

                if (utilization < 0)
                    cout << "Vehicle not found or its load/capacity data is invalid.\n";
                else
                    cout << "Vehicle utilization: " << utilization << "%\n";

                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid fleet-menu option.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

// ============================================================
// ROAD NETWORK MANAGEMENT
// MEMBER 2: GRAPH + DIJKSTRA'S SHORTEST PATH
// ============================================================

void addRoadMenu()
{
    displayLocations();

    int a = readInteger("\nFirst location ID: ");
    int b = readInteger("Second location ID: ");
    int cost = readInteger("Base travel cost: ");

    addRoad(a, b, cost);
}

void roadNetworkMenu()
{
    int choice;

    do
    {
        cout << "\n========== ROAD NETWORK MANAGEMENT ==========\n";
        cout << "1. Display road network\n";
        cout << "2. Display location directory\n";
        cout << "3. Rename a location\n";
        cout << "4. Add a road\n";
        cout << "5. Update road base cost\n";
        cout << "6. Block a road\n";
        cout << "7. Reopen a blocked road\n";
        cout << "8. Set traffic level on a road\n";
        cout << "0. Back to main menu\n";

        choice = readInteger("Choose an option: ");

        switch (choice)
        {
            case 1:
                displayRoads();
                break;

            case 2:
                displayLocations();
                break;

            case 3:
            {
                displayLocations();

                int location = readInteger("Location ID to rename: ");
                string name = readText("New location name: ");

                setLocationName(location, name);
                break;
            }

            case 4:
                addRoadMenu();
                break;

            case 5:
            {
                displayLocations();

                int a = readInteger("First location ID: ");
                int b = readInteger("Second location ID: ");
                int cost = readInteger("New base travel cost: ");

                updateRoadCost(a, b, cost);
                break;
            }

            case 6:
            {
                displayLocations();

                int a = readInteger("First location ID: ");
                int b = readInteger("Second location ID: ");

                blockRoad(a, b);
                break;
            }

            case 7:
            {
                displayLocations();

                int a = readInteger("First location ID: ");
                int b = readInteger("Second location ID: ");

                reopenRoad(a, b);
                break;
            }

            case 8:
            {
                displayLocations();

                int a = readInteger("First location ID: ");
                int b = readInteger("Second location ID: ");
                cout << "0. Low traffic\n";
                cout << "1. Medium traffic\n";
                cout << "2. High traffic\n";

                int level = readInteger("Select traffic level: ");
                setTrafficCondition(a, b, level);
                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid road-network option.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

// ============================================================
// ROUTE PLANNING AND ANALYTICS
// MEMBER 2 + MEMBER 3 + MEMBER 4 INTEGRATION
// ============================================================

void shortestPathMenu()
{
    displayLocations();

    int start = readInteger("\nStarting location ID: ");
    int finish = readInteger("Destination location ID: ");

    int path[MAX_LOCATIONS];
    int count = 0;

    int cost = shortestPath(start, finish, path, count);

    if (cost == INF)
    {
        cout << "No route is available between these locations.\n";
        return;
    }

    cout << "\nShortest route: ";
    displayPath(path, count);
    cout << "\nEffective travel cost: " << cost << "\n";
}

void routeMenu()
{
    int choice;

    do
    {
        cout << "\n========== ROUTE PLANNING & ANALYTICS ==========\n";
        cout << "1. Find shortest path between two locations\n";
        cout << "2. Analyze a route (base cost and traffic overhead)\n";
        cout << "3. Find an alternative route\n";
        cout << "4. Display optimized route for a vehicle\n";
        cout << "5. Display baseline route for a vehicle\n";
        cout << "6. Compare optimized and baseline strategies\n";
        cout << "0. Back to main menu\n";

        choice = readInteger("Choose an option: ");

        switch (choice)
        {
            case 1:
                shortestPathMenu();
                break;

            case 2:
            {
                displayLocations();

                int start = readInteger("Starting location ID: ");
                int finish = readInteger("Destination location ID: ");

                analyzeRoute(start, finish);
                break;
            }

            case 3:
            {
                displayLocations();

                int start = readInteger("Starting location ID: ");
                int finish = readInteger("Destination location ID: ");

                findAlternativeRoute(start, finish);
                break;
            }

            case 4:
            case 5:
            {
                int id = readInteger("Enter vehicle ID: ");
                displayRoute(id, choice == 4);
                break;
            }

            case 6:
            {
                int id = readInteger("Enter vehicle ID: ");
                compareStrategies(id);
                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid route-menu option.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

// ============================================================
// DELIVERY OPERATIONS
// MEMBER 3 ASSIGNMENT + MEMBER 4 DELIVERY COMPLETION
// ============================================================

void deliveryMenu()
{
    int choice;

    do
    {
        cout << "\n========== DELIVERY OPERATIONS ==========\n";
        cout << "1. Assign all arrived pending packages\n";
        cout << "2. Assign one selected pending package\n";
        cout << "3. Complete deliveries for a vehicle\n";
        cout << "4. Handle a vehicle breakdown immediately\n";
        cout << "0. Back to main menu\n";

        choice = readInteger("Choose an option: ");

        switch (choice)
        {
            case 1:
                assignPendingPackages();
                break;

            case 2:
            {
                int id = readInteger("Enter package ID: ");
                Package* package = findPackage(id);

                if (package == NULL)
                    cout << "Package not found.\n";
                else
                    assignOnePackage(package);

                break;
            }

            case 3:
            {
                int id = readInteger("Enter vehicle ID: ");
                completeDeliveries(id);
                break;
            }

            case 4:
            {
                int id = readInteger("Enter vehicle ID: ");
                handleBreakdown(id);
                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid delivery-menu option.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

// ============================================================
// EVENT MANAGEMENT
// MEMBER 4: CIRCULAR QUEUE + EVENT PROCESSING
// ============================================================

void queueEventMenu()
{
    int choice;

    do
    {
        cout << "\n========== ADD EVENT TO QUEUE ==========\n";
        cout << "1. Road-block event\n";
        cout << "2. Traffic-increase event\n";
        cout << "3. Vehicle-breakdown event\n";
        cout << "4. Package-priority-change event\n";
        cout << "0. Back to event menu\n";

        choice = readInteger("Choose event type: ");

        switch (choice)
        {
            case 1:
            {
                displayLocations();

                int a = readInteger("First road location ID: ");
                int b = readInteger("Second road location ID: ");

                enqueueEvent(1, a, b, 0);
                break;
            }

            case 2:
            {
                displayLocations();

                int a = readInteger("First road location ID: ");
                int b = readInteger("Second road location ID: ");
                int extra = readInteger("Additional travel cost: ");

                enqueueEvent(2, a, b, extra);
                break;
            }

            case 3:
            {
                int id = readInteger("Vehicle ID that broke down: ");
                enqueueEvent(3, id, 0, 0);
                break;
            }

            case 4:
            {
                int id = readInteger("Package ID: ");
                int priority = readInteger("New priority (1-4): ");

                enqueueEvent(4, id, 0, priority);
                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid event type.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

void eventMenu()
{
    int choice;

    do
    {
        cout << "\n========== EVENT CONTROL CENTER ==========\n";
        cout << "Events currently waiting: " << eventQueue.count << "\n";
        cout << "1. Add an event to the queue\n";
        cout << "2. Process queued events and replan deliveries\n";
        cout << "0. Back to main menu\n";

        choice = readInteger("Choose an option: ");

        switch (choice)
        {
            case 1:
                queueEventMenu();
                break;

            case 2:
                processEvents();
                break;

            case 0:
                break;

            default:
                cout << "Invalid event-menu option.\n";
        }

        if (choice != 0) autoSave();
    } while (choice != 0);
}

// ============================================================
// SIMULATION CLOCK AND PERFORMANCE SUMMARY
// ============================================================

void advanceSimulationTime()
{
    int amount = readInteger("Advance simulation by how many time units? ");

    if (amount <= 0)
    {
        cout << "Time advance must be greater than zero.\n";
        return;
    }

    if (currentTime > INT_MAX - amount)
    {
        cout << "Time advance is too large.\n";
        return;
    }

    currentTime += amount;

    cout << "Simulation time is now: " << currentTime << "\n";

    updateTrafficByTime();

    cout << "Newly arrived packages can now be assigned.\n";
}

void displayPerformanceSummary()
{
    cout << "\n========== SYSTEM PERFORMANCE ==========\n";
    cout << "Current simulation time: " << currentTime << "\n";
    cout << "Total travel cost: " << totalTravelCost << "\n";
    cout << "Delivered packages: " << deliveredCount << "\n";
    cout << "Delayed deliveries: " << delayedCount << "\n";

    if (deliveredCount > 0)
    {
        float onTimePercentage =
            (deliveredCount - delayedCount) * 100.0f / deliveredCount;

        cout << "On-time delivery percentage: "
             << onTimePercentage << "%\n";
    }
    else
    {
        cout << "On-time delivery percentage: Not available yet.\n";
    }

    cout << "\n";
    displayPendingPackages();
    displayFleetSummary();

    cout << "========================================\n";
}

// ============================================================
// MAIN MENU
// ============================================================

void displayMainMenu()
{
    cout << "\n\n====================================================\n";
    cout << "          SMART DELIVERY & LOGISTICS SYSTEM\n";
    cout << "====================================================\n";
    cout << "Simulation Time: " << currentTime << "\n\n";

    cout << "1.  Package Management\n";
    cout << "2.  Fleet / Vehicle Management\n";
    cout << "3.  Road Network Management\n";
    cout << "4.  Delivery Operations\n";
    cout << "5.  Route Planning & Analytics\n";
    cout << "6.  Event Control Center\n";
    cout << "7.  Advance Simulation Time\n";
    cout << "8.  Display Complete System Overview\n";
    cout << "9.  Display Performance Summary\n";
    cout << "10. Save System Data\n";
    cout << "11. Load Saved System Data\n";
    cout << "0.  Exit\n";

    cout << "----------------------------------------------------\n";
}

int main()
{
    initializeSystem();

    cout << "\n====================================================\n";
    cout << "       WELCOME TO SMART DELIVERY & LOGISTICS\n";
    cout << "====================================================\n";

    cout << "\nChoose how you want to start:\n";
    cout << "1. Load previously saved data\n";
    cout << "2. Load demonstration data\n";
    cout << "3. Start with an empty system\n";

    int startupChoice;

    do
    {
        startupChoice = readInteger("Your choice: ");

        if (startupChoice < 1 || startupChoice > 3)
            cout << "Please choose 1, 2 or 3.\n";

    } while (startupChoice < 1 || startupChoice > 3);


    if (startupChoice != 1 && ifstream("Data/simulation.txt").good() &&
        !readYesNo("Replace your saved data? Y overwrites it, N keeps and loads it (Y/N): "))
        startupChoice = 1;

    // OPTION 1: LOAD PREVIOUSLY SAVED DATA

    if (startupChoice == 1)
    {
        if (loadAllData())
        {
            cout << "\nPreviously saved data loaded successfully.\n";
        }
        else
        {
            cout << "\nNo saved data found or loading failed.\n";
            cout << "Closing to protect your files.\n";
            return 1;
        }
    }


    // OPTION 2: LOAD DEMONSTRATION DATA

    else if (startupChoice == 2)
    {
        initializeSystem();
        addSampleData();

        cout << "\nDemonstration data loaded successfully.\n";
    }


    // OPTION 3: START WITH EMPTY SYSTEM

    else
    {
        initializeSystem();

        cout << "\nThe system is ready for your own data.\n";

        if (readYesNo("Would you like to name the locations now? (Y/N): "))
        {
            for (int i = 0; i < MAX_LOCATIONS; i++)
            {
                cout << "\nLocation ID " << i << "\n";

                string name = readText("Enter location name: ");

                if (!name.empty())
                    setLocationName(i, name);
            }
        }

        cout << "\nNext, add roads, vehicles and packages from their respective menus.\n";
    }


    if (startupChoice != 1) autoSave();

    // MAIN MENU

    int choice;

    do
    {
        displayMainMenu();

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                packageMenu();
                break;

            case 2:
                vehicleMenu();
                break;

            case 3:
                roadNetworkMenu();
                break;

            case 4:
                deliveryMenu();
                break;

            case 5:
                routeMenu();
                break;

            case 6:
                eventMenu();
                break;

            case 7:
                advanceSimulationTime();
                autoSave();
                break;

            case 8:
                cout << "\n========== COMPLETE SYSTEM OVERVIEW ==========\n";

                displayLocations();
                displayRoads();
                displayPackages();
                displayVehicles();

                cout << "Queued events: " << eventQueue.count << "\n";
                cout << "==============================================\n";
                break;

            case 9:
                displayPerformanceSummary();
                break;


            // SAVE DATA

            case 10:
                if (saveAllData())
                    cout << "\nSystem data saved successfully.\n";
                else
                    cout << "\nError: System data could not be saved.\n";

                break;


            // LOAD DATA

            case 11:
                if (readYesNo("Loading will replace current system data. Continue? (Y/N): "))
                {
                    if (loadAllData())
                        cout << "\nSaved system data loaded successfully.\n";
                    else
                    {
                        cerr << "Load failed. Closing without overwriting files.\n";
                        return 1;
                    }
                }

                break;


            // EXIT

            case 0:
                cout << "\nSaving system data before closing...\n";

                if (saveAllData())
                    cout << "System data saved successfully.\n";
                else
                {
                    cout << "Save failed. Check Data and retry with option 10.\n";
                    choice = -1;
                    break;
                }

                cout << "Closing Smart Delivery System...\n";
                break;


            default:
                cout << "Invalid main-menu choice. Please try again.\n";
        }

    } while (choice != 0);


    // RELEASE DYNAMICALLY ALLOCATED MEMORY

    clearPackageData();
    clearVehicles();

    cout << "\nAll dynamically allocated package, priority and vehicle data released.\n";

    cout << "Thank you for using Smart Delivery & Logistics System.\n";

    return 0;
}