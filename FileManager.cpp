#include "FileManager.h"
#include "project.h"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ============================================================
// STEP 1: SAVE PACKAGES
// ============================================================

bool savePackages()
{
    ofstream file("Data/packages.txt");

    if (!file)
        return false;

    Package* p = packageHead;

    while (p != NULL)
    {
        file << p->id << ' '
             << p->destination << ' '
             << p->weight << ' '
             << p->priority << ' '
             << p->deadline << ' '
             << p->arrivalTime << ' '
             << p->status << ' '
             << p->vehicleID << '\n';

        p = p->next;
    }

    file.close();
    return !file.fail();
}

// ============================================================
// STEP 2: LOAD PACKAGES
// ============================================================

bool loadPackages()
{
    ifstream file("Data/packages.txt");

    if (!file)
        return false;

    clearPackageData();

    int id, destination, priority, deadline;
    int arrival, status, vehicleID;
    float weight;

    while (true)
    {
        if (!(file >> id))
        {
            if (file.eof() && !file.bad())
                break;

            return false;
        }

        if (!(file >> destination >> weight
                  >> priority >> deadline >> arrival
                  >> status >> vehicleID))
        {
            return false;
        }

        // Validate package status.

        if (status < 0 || status > 3)
            return false;

        // An assigned package must have a valid vehicle ID.

        if (status == 1 && vehicleID <= 0)
            return false;

        if (!addPackage(id, destination, weight,
                        priority, deadline, arrival))
        {
            return false;
        }

        Package* p = findPackage(id);

        if (p != NULL)
        {
            p->status = status;
            p->vehicleID = vehicleID;
        }
        else
        {
            return false;
        }
    }

    file.close();
    return !file.bad();
}

// ============================================================
// STEP 3: SAVE VEHICLES
// ============================================================

bool saveVehicles()
{
    ofstream file("Data/vehicles.txt");

    if (!file)
        return false;

    Vehicle* v = vehicleHead;

    while (v != NULL)
    {
        file << v->id << ' '
             << v->capacity << ' '
             << v->currentLoad << ' '
             << v->location << ' '
             << v->available << '\n';

        v = v->next;
    }

    file.close();
    return !file.fail();
}

// ============================================================
// STEP 4: LOAD VEHICLES
// ============================================================

bool loadVehicles()
{
    ifstream file("Data/vehicles.txt");

    if (!file)
        return false;

    clearVehicles();

    int id, location, available;
    float capacity, load;

    while (true)
    {
        if (!(file >> id))
        {
            if (file.eof() && !file.bad())
                break;

            return false;
        }

        if (!(file >> capacity >> load
                  >> location >> available))
        {
            return false;
        }

        // Validate vehicle load against its capacity.

        if (load < 0 || load > capacity)
            return false;

        if (!addVehicle(id, capacity, location))
            return false;

        Vehicle* v = findVehicle(id);

        if (v != NULL)
        {
            v->currentLoad = load;
            v->available = (available != 0);
        }
        else
        {
            return false;
        }
    }

    file.close();
    return !file.bad();
}

// ============================================================
// STEP 5: SAVE LOCATION NAMES
// ============================================================

bool saveLocations()
{
    ofstream file("Data/locations.txt");

    if (!file)
        return false;

    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        file << i << ' ' << locationNames[i] << '\n';
    }

    file.close();
    return !file.fail();
}

// ============================================================
// STEP 6: LOAD LOCATION NAMES
// ============================================================

bool loadLocations()
{
    ifstream file("Data/locations.txt");

    if (!file)
        return false;

    int id;
    string name;

    bool loaded[MAX_LOCATIONS] = { false };
    int count = 0;

    while (true)
    {
        if (!(file >> id))
        {
            if (file.eof() && !file.bad())
                break;

            return false;
        }

        if (!getline(file, name))
            return false;

        if (!isValidLocation(id))
            return false;

        if (loaded[id])
            return false;

        // Remove the space written after the location ID.

        if (!name.empty() && name[0] == ' ')
            name.erase(0, 1);

        locationNames[id] = name;

        loaded[id] = true;
        count++;
    }

    file.close();

    if (file.bad())
        return false;

    // Every location must have a saved record.

    return (count == MAX_LOCATIONS);
}

// ============================================================
// STEP 7: SAVE ROAD NETWORK
// ============================================================

bool saveRoads()
{
    ofstream file("Data/roads.txt");

    if (!file)
        return false;

    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        for (int j = 0; j < MAX_LOCATIONS; j++)
        {
            file << i << ' '
                 << j << ' '
                 << road[i][j] << ' '
                 << blockedRoadCost[i][j] << ' '
                 << traffic[i][j] << '\n';
        }
    }

    file.close();
    return !file.fail();
}

// ============================================================
// STEP 8: LOAD ROAD NETWORK
// ============================================================

bool loadRoads()
{
    ifstream file("Data/roads.txt");

    if (!file)
        return false;

    initializeRoads();

    int a, b, cost, blocked, level;

    bool loaded[MAX_LOCATIONS][MAX_LOCATIONS] = {};

    int count = 0;

    while (true)
    {
        if (!(file >> a))
        {
            if (file.eof() && !file.bad())
                break;

            return false;
        }

        if (!(file >> b >> cost >> blocked >> level))
            return false;

        if (!isValidLocation(a) || !isValidLocation(b))
            return false;

        // Validate traffic level.

        if (level < LOW_TRAFFIC || level > HIGH_TRAFFIC)
            return false;

        // Prevent duplicate road records.

        if (loaded[a][b])
            return false;

        road[a][b] = cost;
        blockedRoadCost[a][b] = blocked;
        traffic[a][b] = level;

        loaded[a][b] = true;
        count++;
    }

    file.close();

    if (file.bad())
        return false;

    // Check that the complete road matrix was restored.

    return (count == MAX_LOCATIONS * MAX_LOCATIONS);
}

// ============================================================
// STEP 9: SAVE PENDING EVENTS
// ============================================================

bool saveEvents()
{
    ofstream file("Data/events.txt");

    if (!file)
        return false;

    for (int i = 0; i < eventQueue.count; i++)
    {
        int index = (eventQueue.front + i) % MAX_EVENTS;

        Event e = eventQueue.items[index];

        file << e.type << ' '
             << e.first << ' '
             << e.second << ' '
             << e.value << '\n';
    }

    file.close();
    return !file.fail();
}

// ============================================================
// STEP 10: LOAD PENDING EVENTS
// ============================================================

bool loadEvents()
{
    ifstream file("Data/events.txt");

    if (!file)
        return false;

    // Clear the existing event queue.

    eventQueue.front = 0;
    eventQueue.rear = -1;
    eventQueue.count = 0;

    int type, first, second, value;

    while (true)
    {
        if (!(file >> type))
        {
            if (file.eof() && !file.bad())
                break;

            return false;
        }

        if (!(file >> first >> second >> value))
            return false;

        // Prevent exceeding the event queue capacity.

        if (eventQueue.count >= MAX_EVENTS)
            return false;

        // Validate event before accepting it.

        if (!enqueueEvent(type, first, second, value))
            return false;
    }

    file.close();
    return !file.bad();
}

// ============================================================
// STEP 11: SAVE SIMULATION STATISTICS
// ============================================================

bool saveSimulation()
{
    ofstream file("Data/simulation.txt");

    if (!file)
        return false;

    file << currentTime << ' '
         << totalTravelCost << ' '
         << deliveredCount << ' '
         << delayedCount << '\n';

    file.close();
    return !file.fail();
}

// ============================================================
// STEP 12: LOAD SIMULATION STATISTICS
// ============================================================

bool loadSimulation()
{
    ifstream file("Data/simulation.txt");

    if (!file)
        return false;

    if (!(file >> currentTime
               >> totalTravelCost
               >> deliveredCount
               >> delayedCount))
    {
        return false;
    }

    // Reject unexpected extra data.

    file >> ws;

    bool success = file.eof() && !file.bad();

    file.close();
    return success;
}

// ============================================================
// STEP 13: SAVE ALL SYSTEM DATA
// ============================================================

bool saveAllData()
{
    bool packagesSaved = savePackages();
    bool vehiclesSaved = saveVehicles();
    bool locationsSaved = saveLocations();
    bool roadsSaved = saveRoads();
    bool eventsSaved = saveEvents();
    bool simulationSaved = saveSimulation();

    if (packagesSaved && vehiclesSaved &&
        locationsSaved && roadsSaved &&
        eventsSaved && simulationSaved)
    {
        cout << "\nAll system data saved successfully.\n";
        return true;
    }

    cout << "\nSome files could not be saved.\n";
    cout << "Check the Data folder and try again.\n";

    return false;
}

// ============================================================
// STEP 14: LOAD ALL SYSTEM DATA
// ============================================================

bool loadAllData()
{
    // Check that all required files exist before loading.

    ifstream packagesFile("Data/packages.txt");
    ifstream vehiclesFile("Data/vehicles.txt");
    ifstream locationsFile("Data/locations.txt");
    ifstream roadsFile("Data/roads.txt");
    ifstream eventsFile("Data/events.txt");
    ifstream simulationFile("Data/simulation.txt");

    if (!packagesFile || !vehiclesFile ||
        !locationsFile || !roadsFile ||
        !eventsFile || !simulationFile)
    {
        cout << "\nNo complete saved system data found.\n";
        return false;
    }

    packagesFile.close();
    vehiclesFile.close();
    locationsFile.close();
    roadsFile.close();
    eventsFile.close();
    simulationFile.close();

    // Reset the system before restoring saved data.

    initializeSystem();

    // Load roads first because loadRoads() calls
    // initializeRoads(), which may reset location names.

    bool roadsLoaded = loadRoads();
    bool locationsLoaded = loadLocations();
    bool vehiclesLoaded = loadVehicles();
    bool packagesLoaded = loadPackages();
    bool eventsLoaded = loadEvents();
    bool simulationLoaded = loadSimulation();

    if (!(roadsLoaded && locationsLoaded &&
          vehiclesLoaded && packagesLoaded &&
          eventsLoaded && simulationLoaded))
    {
        cout << "\nError while loading saved system data.\n";
        cout << "One or more files may be incomplete or corrupted.\n";
        return false;
    }

    // Clear the existing priority queue.

    while (removeHighestPriority() != -1)
    {
    }

    // Rebuild the priority queue from pending packages.

    for (Package* p = packageHead; p != NULL; p = p->next)
    {
        if (p->status == 0 && p->arrivalTime <= currentTime)
        {
            insertPriority(p->id, p->priority, p->deadline);
        }
    }

    cout << "\nPreviously saved system data loaded successfully.\n";

    return true;
}