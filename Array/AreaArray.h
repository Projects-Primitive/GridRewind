#ifndef AREAARRAY_H
#define AREAARRAY_H

#include "../common.h"

int freeSlots();                  // Number of free slots
int findArea(string name);        // Area find,if not found return -1

// Add New Area
bool addArea(string name, int substation, bool critical, int demand);

// Edit Area Information
bool editArea(int index, string name, int substation, bool critical, int demand);

bool deleteArea(int index);       // delete area
void displayAreas();              // Display the area information

#endif
