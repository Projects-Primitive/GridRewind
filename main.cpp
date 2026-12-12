// main.cpp - GridRewind: sobar module ek sathe jora
#include <iostream>
#include <string>
#include "common.h"
#include "Array/AreaArray.h"
#include "Graph/graph.h"
#include "Queue/schedule.h"
#include "Stack/PlanStack.h"
#include "Tree/tree.h"
#include "Linked list/EventLog.h"
using namespace std;

// ---- Shared data (common.h e extern, asol jaygay ekhane) ----
Area areas[MAX_AREAS];
int areaCount = 0;
Plan currentPlan;
bool substationFailed[2] = {false, false};

// ---- Jinnat er schedule.cpp eta chay kintu kothao banano nai, tai ekhane ----
// Ekta area er ager ba porer ghonta off thakle false (cut er moddhe 1 ghonta bijli lagbe)
bool hasOneHourGap(int area, int hour) {
    if (hour > 0 && currentPlan.off[area][hour - 1]) return false;
    if (hour < HOURS - 1 && currentPlan.off[area][hour + 1]) return false;
    return true;
}

const int NORMAL_SUPPLY = 40;
const int EMERGENCY_SUPPLY = 34;
int currentSupply = NORMAL_SUPPLY;
int maxOffAtOnce = 1;

// ---- Chhoto helper ----
static int readInt(const string &msg) {              // number nao, bhul hole abar jiggesh
    while (true) {
        cout << msg;
        string line;
        if (!getline(cin, line)) return 0;
        try {
            size_t used = 0;
            int x = stoi(line, &used);
            if (used == line.size()) return x;
        } catch (...) {}
        cout << "Please enter a number.\n";
    }
}

static string readText(const string &msg) {
    cout << msg;
    string s;
    getline(cin, s);
    return s;
}

static void waitEnter() {
    cout << "\nPress ENTER to continue...";
    string s;
    getline(cin, s);
}

// area bodlale graph, bhag, schedule shob abar toiri
static void replan(const string &reason) {
    buildPowerGraph();                       // graph abar banao (area change hole dorkar)
    calculateDistribution(currentSupply);    // bijli bhag koro
    buildSchedule(maxOffAtOnce);             // cut er schedule banao
    push(currentPlan);                       // Undo er jonno plan save
    insertLast(0, reason);                   // log e likho
}

// ---- Page 1: Area Info (Naima) ----
static void pageAreas() {
    while (true) {
        cout << "\n===== PAGE 1 | AREA INFO =====\n";
        displayAreas();
        cout << "\n[1] Add  [2] Edit  [3] Delete  [0] Back\n";
        int c = readInt("Select option: ");
        if (c == 0) return;
        if (c == 1) {
            string n = readText("Name: ");
            int s = readInt("Substation (0 or 1): ");
            int cr = readInt("Critical? (1 = yes, 0 = no): ");
            int d = readInt("Demand (W): ");
            if (addArea(n, s, cr == 1, d)) replan("Area added: " + n);
        } else if (c == 2) {
            int idx = readInt("Area number to edit (1-" + to_string(areaCount) + "): ") - 1;
            string n = readText("New name: ");
            int s = readInt("Substation (0 or 1): ");
            int cr = readInt("Critical? (1 = yes, 0 = no): ");
            int d = readInt("Demand (W): ");
            if (editArea(idx, n, s, cr == 1, d)) replan("Area edited: " + n);
        } else if (c == 3) {
            int idx = readInt("Area number to delete (1-" + to_string(areaCount) + "): ") - 1;
            if (deleteArea(idx)) replan("Area deleted");
        }
    }
}

// ---- Page 2: Power Network (Sadia) ----
static void pageNetwork() {
    pagePowerNetwork();                      // Sadia er graph screen
    replan("Network page used (substation status may have changed)");
}

// ---- Page 3: Schedule (Jinnat) ----
static void pageSchedule() {
    cout << "\n===== PAGE 3 | POWER CUT SCHEDULE =====\n";
    cout << "Supply: " << currentSupply << " W\n\n";
    showSchedule();
    cout << "\nGrid tree:\n";
    buildGridTree();
    showGridTree();
    waitEnter();
}

// ---- Page 4: Emergency + Undo (Samia) ----
static void pageEmergency() {
    while (true) {
        cout << "\n===== PAGE 4 | EMERGENCY MODE =====\n";
        cout << "Current supply: " << currentSupply << " W"
             << (currentSupply == EMERGENCY_SUPPLY ? "  (EMERGENCY)" : "") << "\n";
        cout << "[1] Start Emergency (" << EMERGENCY_SUPPLY << " W)   [2] Undo (old plan)   [3] Saved plans   [0] Back\n";
        int c = readInt("Select option: ");
        if (c == 0) return;
        if (c == 1) {
            currentSupply = EMERGENCY_SUPPLY;
            maxOffAtOnce = 2;                // emergency e 2 ta area ek sathe off hote pare
            calculateDistribution(currentSupply);
            buildSchedule(maxOffAtOnce);
            push(currentPlan);
            insertLast(0, "Emergency ON: supply " + to_string(currentSupply) + " W");
            cout << "New plan made.\n";
            showSchedule();
        } else if (c == 2) {
            Plan old;
            if (pop(old)) {                  // pop() ager plan ta ferot dey
                currentPlan = old;
                currentSupply = currentPlan.totalSupply;
                maxOffAtOnce = (currentSupply == EMERGENCY_SUPPLY) ? 2 : 1;
                insertLast(0, "Undo: old plan restored (" + to_string(currentSupply) + " W)");
                cout << "Old plan restored.\n";
                showSchedule();
            }
        } else if (c == 3) {
            displayStack();
        }
    }
}

// ---- Page 5: Decision Log (Samia) ----
static void pageLog() {
    cout << "\n===== PAGE 5 | DECISION LOG =====\n";
    displayEvents();
    waitEnter();
}

int main() {
    // Sample data
    addArea("Hospital", 0, true, 8);
    addArea("Industry", 1, true, 10);
    addArea("House 1", 0, false, 7);
    addArea("House 2", 0, false, 6);
    addArea("House 3", 1, false, 7);
    addArea("House 4", 1, false, 6);

    replan("System started (" + to_string(NORMAL_SUPPLY) + " W)");

    while (true) {
        cout << "\n=========== GRIDREWIND | ENERGY CONTROL SYSTEM ===========\n";
        cout << "Supply: " << currentSupply << " W   Areas: " << areaCount << "\n\n";
        cout << "[1] Area Info\n[2] Power Network Map\n[3] Power Cut Schedule\n"
             << "[4] Emergency Mode / Undo\n[5] Decision Log\n[0] Exit\n";
        int c = readInt("Select option: ");
        if (c == 0) break;
        if (c == 1) pageAreas();
        else if (c == 2) pageNetwork();
        else if (c == 3) pageSchedule();
        else if (c == 4) pageEmergency();
        else if (c == 5) pageLog();
        else cout << "Please choose 0 to 5.\n";
    }
    cout << "Goodbye!\n";
    return 0;
}