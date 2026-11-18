#include "../common.h"  // Root folder theke shared data access  // Shared area and plan information
#include "graph.h"   // Graph module function declarations
#include <cmath>  // round() use korar jonno

void calculateDistribution(int totalSupply) {  // Calculates power distribution
    currentPlan.totalSupply = totalSupply;  // Saves the available electricity
    
    for (int i = 0; i < areaCount; i++)
     {
    currentPlan.allocated[i] = 0;  // Initially no power is allocated
    currentPlan.cutHours[i] = 0;   // Initially no power cut hours
     }
     int remainingSupply = totalSupply;  // Power left after each allocation

    for (int i = 0; i < areaCount; i++) 
    {
    if (areas[i].critical) 
     {  // Checks whether the area is critical
        currentPlan.allocated[i] = areas[i].demand;  // Gives full required power
        remainingSupply -= areas[i].demand;  // Reduces remaining supply
     }
    }
    int totalNormalDemand = 0;  // Stores total demand of Normal areas

    for (int i = 0; i < areaCount; i++)
     {
        if (!areas[i].critical)
         {  // Checks Normal areas only
        totalNormalDemand += areas[i].demand;  // Adds their demands
         }
    }

    int normalSupply = remainingSupply;  // Power available for Normal areas
    
    if (totalNormalDemand > 0) 
    {  // Avoids division by zero

      for (int i = 0; i < areaCount; i++) 
      {

        if (!areas[i].critical) 
        {  // Normal areas only

            currentPlan.allocated[i] =
                (areas[i].demand * normalSupply) / totalNormalDemand;
            // Allocates power according to demand ratio
        }
      }
      int distributed = 0;  // Total power already allocated

      for (int i = 0; i < areaCount; i++)
       {
        if (!areas[i].critical) 
        {
        distributed += currentPlan.allocated[i];  // Adds Normal allocations
        }
       }

    int leftover = normalSupply - distributed;  // Finds unused power

      for (int i = 0; i < areaCount && leftover > 0; i++) 
      {
        if (!areas[i].critical && areas[i].demand > 0)
        {
        currentPlan.allocated[i]++;  // Gives one extra watt
        leftover--;
        }
      }
    }
    
    for (int i = 0; i < areaCount; i++) 
    {

      if (!areas[i].critical && areas[i].demand > 0) 
      {

        double ratio = (double)currentPlan.allocated[i] / areas[i].demand;
        // Calculates how much of the demand is supplied

        currentPlan.cutHours[i] = round(24.0 * (1.0 - ratio));
        // Calculates daily power cut hours
      }
    }
    for (int i = 0; i < areaCount; i++) 
    {
      for (int h = 0; h < HOURS; h++) 
      {
        currentPlan.off[i][h] = false;  // Initially all areas have power
      }
    }
}