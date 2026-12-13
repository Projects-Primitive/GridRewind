#include "common.h"
#include "schedule.h"
#include <iostream>
#include <queue>
#include <iomanip>
#include <string>
using namespace std;



void buildSchedule(int maxOffAtOnce) {
    // clear the table
    for (int a = 0; a < MAX_AREAS; a++) {
        for (int h = 0; h < HOURS; h++) {
            currentPlan.off[a][h] = false;
        }
    }

    // put waiting areas in the Queue
    queue<int> waiting;
    int remaining[MAX_AREAS];

    for (int a = 0; a < MAX_AREAS; a++) {
        remaining[a] = 0;
    }

    for (int a = 0; a < areaCount; a++) {
        if (!areas[a].critical) {
            remaining[a] = currentPlan.cutHours[a];

            if (remaining[a] > 0) {
                waiting.push(a);
            }
        }
    }

    // how many hours must have a cut
    int totalCuts = 0;
    for (int a = 0; a < areaCount; a++) {
        totalCuts += remaining[a];
    }

    int cutHoursNeeded = (totalCuts + maxOffAtOnce - 1) / maxOffAtOnce;

    // list of free hours (all 24 hours, no Peak Hour now)
    int freeList[HOURS];
    int count = 0;
    for (int h = 0; h < HOURS; h++) {
        freeList[count] = h;
        count++;
    }

    // never use more hours than the free hours we have
    int slots = cutHoursNeeded;
    if (slots > count) {
        slots = count;
    }

    bool cutHour[HOURS];
    for (int h = 0; h < HOURS; h++) {
        cutHour[h] = false;
    }

    for (int i = 0; i < slots; i++) {
        int index = i * count / slots;
        cutHour[freeList[index]] = true;
    }

       // go through the 24 hours
    for (int h = 0; h < HOURS; h++) {
        if (!cutHour[h]) {
            continue;
        }

        int offNow = 0;
        int tries = (int)waiting.size();

        while (offNow < maxOffAtOnce && tries > 0) {
            int a = waiting.front();
            waiting.pop();
            tries--;

            currentPlan.off[a][h] = true;
            remaining[a]--;
            offNow++;

            if (remaining[a] > 0) {
                waiting.push(a);
            }
        }
    }
}


void showSchedule() {
    // upore hour number (12, 1, 2 ... 11, 12, 1 ... 11)
    cout << left << setw(12) << "Hour";
    for (int h = 0; h < HOURS; h++) {
        int h12 = h % 12;
        if (h12 == 0) h12 = 12;
        cout << setw(4) << h12;
    }
    cout << endl;

    // tar niche AM / PM
    cout << setw(12) << "";
    for (int h = 0; h < HOURS; h++) {
        cout << setw(4) << (h < 12 ? "AM" : "PM");
    }
    cout << endl;

    for (int a = 0; a < areaCount; a++) {
        cout << left << setw(12) << areas[a].name;
        for (int h = 0; h < HOURS; h++) {
            cout << setw(4) << (currentPlan.off[a][h] ? "X" : ".");
        }
        cout << endl;
    }
}
