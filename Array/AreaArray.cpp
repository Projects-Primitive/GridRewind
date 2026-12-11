#include <iostream>
#include <iomanip>
#include "AreaArray.h"
using namespace std;

// Check the user input either valid or invalid
static bool validData(string name, int substation, int demand)
{
    if (name == "")
    {
        cout << "Name cannot be empty!" << endl;
        return false;
    }
    if (substation != 0 && substation != 1)
    {
        cout << "Substation must be 0 or 1!" << endl;
        return false;
    }
    if (demand <= 0)
    {
        cout << "Demand must be more than 0!" << endl;
        return false;
    }
    return true;
}

// Calculate the number of free slots
int freeSlots()
{
    return MAX_AREAS - areaCount;
}

// find area using linear search
int findArea(string name)
{
    for (int i = 0; i < areaCount; i++)
    {
        if (areas[i].name == name)
        {
            return i;
        }
    }
    return -1;
}

// Add Area information
bool addArea(string name, int substation, bool critical, int demand)
{
    if (freeSlots() == 0)
    {
        cout << "No free slot!" << endl;
        return false;
    }
    if (!validData(name, substation, demand))
    {
        return false;
    }
    if (findArea(name) != -1)
    {
        cout << "This area already exists!" << endl;
        return false;
    }

    areas[areaCount].id = areaCount + 1;
    areas[areaCount].name = name;
    areas[areaCount].substation = substation;
    areas[areaCount].critical = critical;
    areas[areaCount].demand = demand;

    // Initially power 0
    currentPlan.allocated[areaCount] = 0;
    currentPlan.cutHours[areaCount] = 0;
  
    for (int i = 0; i < HOURS; i++)
    {
        currentPlan.off[areaCount][i] = false;
    }
  
    areaCount++;
    return true;
}

// Edit Area Information
bool editArea(int index, string name, int substation, bool critical, int demand)
{
    if (index < 0 || index >= areaCount)
    {
        cout << "Area not found!" << endl;
        return false;
    }
    if (!validData(name, substation, demand))
    {
        return false;
    }

    int other = findArea(name);
    if (other != -1 && other != index)
    {
        cout << "This area already exists!" << endl;
        return false;
    }

    areas[index].name = name;
    areas[index].substation = substation;
    areas[index].critical = critical;
    areas[index].demand = demand;
    return true;
}

// Delete and Next area index update
bool deleteArea(int index)
{
    if (index < 0 || index >= areaCount)
    {
        cout << "Area not found!" << endl;
        return false;
    }

    for (int i = index; i < areaCount - 1; i++)
    {
        areas[i] = areas[i + 1];   //upadate area index
        areas[i].id = i + 1;       //ID number update
        currentPlan.allocated[i] = currentPlan.allocated[i + 1];
        currentPlan.cutHours[i] = currentPlan.cutHours[i + 1];
        for (int j = 0; j < HOURS; j++)
        {
            currentPlan.off[i][j] = currentPlan.off[i + 1][j];
        }
    }

    areaCount--;
    return true;
}

// Display area info as table format
void displayAreas()
{
    if (areaCount == 0)
    {
        cout << "No areas yet." << endl;
        return;
    }

    cout << left << setw(5) << " ID " << setw(15) << " Name " << setw(12) << " Substation "
                 << setw(10) << " Priority " << setw(8) << " Demand " << setw(10) << " Received "
                 << " Cut Hours " << endl;

    for (int i = 0; i < areaCount; i++)
    {
        cout << left << setw(5) << areas[i].id
             << setw(15) << areas[i].name
             << setw(12) << areas[i].substation
             << setw(10) << (areas[i].critical ? "Critical" : "Normal")
             << setw(8) << areas[i].demand
             << setw(10) << currentPlan.allocated[i]
             << currentPlan.cutHours[i] << endl;
    }
    cout << "Total areas: " << areaCount << endl;
    cout << "Free slots: " << freeSlots() << endl;
}
