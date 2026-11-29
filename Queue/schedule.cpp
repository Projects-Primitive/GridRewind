#include "common.h"
#include "schedule.h"
#include <iostream>
#include <queue>
using namespace std;

bool isPeakHour(int hour);
bool hasOneHourGap(int area, int hour);

void buildSchedule(int maxOffAtOnce) {
    // Step 6: clear the table
    for (int a = 0; a < MAX_AREAS; a++) {
        for (int h = 0; h < HOURS; h++) {
            currentPlan.off[a][h] = false;
        }
    }

    // Step 7: put waiting areas in the Queue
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

    // Step 10 (part 1): decide the gap between cuts
    int totalCuts = 0;
    for (int a = 0; a < areaCount; a++) {
        totalCuts += remaining[a];
    }

    int freeHours = 0;
    for (int h = 0; h < HOURS; h++) {
        if (!isPeakHour(h)) {
            freeHours++;
        }
    }

    int cutHoursNeeded = (totalCuts + maxOffAtOnce - 1) / maxOffAtOnce;

    bool cutHour[HOURS];
    for (int h = 0; h < HOURS; h++) {
        cutHour[h] = false;
    }

    int freeList[HOURS];
    int count = 0;
    for (int h = 0; h < HOURS; h++) {
        if (!isPeakHour(h)) {
            freeList[count] = h;
            count++;
        }
    }

    for (int i = 0; i < cutHoursNeeded && i < count; i++) {
        int index = i * count / cutHoursNeeded;
        cutHour[freeList[index]] = true;
    }

    // Step 8, 9, 10: go through the 24 hours
    for (int h = 0; h < HOURS; h++) {
        if (isPeakHour(h)) {
            continue;
        }

        if (!cutHour[h]) {
            continue;
        }

        int offNow = 0;
        int tries = (int)waiting.size();

        while (offNow < maxOffAtOnce && tries > 0) {
            int a = waiting.front();
            waiting.pop();
            tries--;

            if (hasOneHourGap(a, h)) {
                currentPlan.off[a][h] = true;
                remaining[a]--;
                offNow++;
            }

            if (remaining[a] > 0) {
                waiting.push(a);
            }
        }
    }
}
void showSchedule() {
    cout << "Hour: ";
    for (int h = 0; h < HOURS; h++) {
        if (h < 10) cout << " ";
        cout << h << " ";
    }
    cout << endl;

    for (int a = 0; a < areaCount; a++) {
        cout << areas[a].name << ": ";
        for (int h = 0; h < HOURS; h++) {
            if (currentPlan.off[a][h]) {
                cout << " X ";
            } else {
                cout << " . ";
            }
        }
        cout << endl;
    }
}