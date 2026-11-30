#ifndef COMMON_H
#define COMMON_H

#include <string>       // String data type use korar jonno
using namespace std;

const int MAX_AREAS = 10;  // Maximum 10 ta area thakbe
const int HOURS = 24;      // 1 day = 24 hours

struct Area {
    int id;                // Unique ID of each area
    string name;           // Area name
    int substation;        // Area kon substation er under e (0 or 1)
    bool critical;         // Critical area kina (Hospital/Industry)
    int demand;            // Area-r electricity demand
};

struct Plan {
    int totalSupply;                    // Total available electricity
    double allocated[MAX_AREAS];           // Each area koto power pabe
    int cutHours[MAX_AREAS];            // Each area koto hours power cut hobe
    bool off[MAX_AREAS][HOURS];         // Kon area kon hour e off thakbe
};

extern Area areas[MAX_AREAS];           // Shared area information
extern int areaCount;                   // Total number of areas
extern Plan currentPlan;                // Current electricity distribution plan
extern bool substationFailed[2];        // Substation 0 or 1 failed kina

#endif
