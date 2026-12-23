
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

// Package file handling
bool savePackages();
bool loadPackages();

// Vehicle file handling
bool saveVehicles();
bool loadVehicles();

// Location file handling
bool saveLocations();
bool loadLocations();

// Road network file handling
bool saveRoads();
bool loadRoads();

// Event file handling
bool saveEvents();
bool loadEvents();

// Simulation statistics file handling
bool saveSimulation();
bool loadSimulation();

// Complete system file handling
bool saveAllData();
bool loadAllData();

#endif
