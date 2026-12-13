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

int normalSupply = 0;                 // user er deya normal supply (shuru te 0)
int currentSupply = 0;                // ekhon cholche je supply (emergency hole kom)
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

// Valid number na dile message dekhay, abar jiggesh kore
static int readRange(const string &msg, int lo, int hi, const string &err) {
    while (true) {
        int x = readInt(msg);
        if (cin.eof()) exit(0);              // input shesh hole bondho
        if (x >= lo && x <= hi) return x;
        cout << err << "\n";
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
    if (currentSupply <= 0) {                // supply na thakle plan hobe na
        insertLast(0, reason + " (no supply yet)");
        return;
    }
    calculateDistribution(currentSupply);    // bijli bhag koro
    buildSchedule(maxOffAtOnce);             // cut er schedule banao
    insertLast(0, reason);                   // log e likho
}

// ---- Page 1: Area Info (Naima) ----
static void pageAreas() {
    while (true) {
        cout << "\n===== PAGE 1 | AREA INFO =====\n";
        displayAreas();
        cout << "\nSupply: " << currentSupply << " W\n";
        cout << "[1] Add  [2] Edit  [3] Delete  [0] Back\n";
        int c = readInt("Select option: ");
        if (c == 0) return;
        if (c == 1) {
            if (freeSlots() == 0) {
                cout << "Array is full! Maximum " << MAX_AREAS << " areas. Delete one first.\n";
                continue;
            }
            string n = readText("Name: ");
            while (n == "" || findArea(n) != -1) {
                cout << (n == "" ? "Name cannot be empty!\n" : "This area already exists!\n");
                n = readText("Name: ");
                if (cin.eof()) exit(0);
            }
            int s = readRange("Substation (0 or 1): ", 0, 1, "Invalid number! Put 0 or 1.");
            int cr = readRange("Critical? (1 = yes, 0 = no): ", 0, 1, "Invalid number! Put 0 or 1.");
            int d = readRange("Demand (W): ", 1, 100000, "Demand must be more than 0!");
            if (addArea(n, s, cr == 1, d)) replan("Area added: " + n);
        } else if (c == 2) {
            if (areaCount == 0) { cout << "No areas to edit.\n"; continue; }
            int idx = readRange("Area number to edit (1-" + to_string(areaCount) + "): ", 1, areaCount,
                                "Invalid area number! Choose 1 to " + to_string(areaCount) + ".") - 1;
            string n = readText("New name: ");
            while (n == "" || (findArea(n) != -1 && findArea(n) != idx)) {
                cout << (n == "" ? "Name cannot be empty!\n" : "This area already exists!\n");
                n = readText("New name: ");
                if (cin.eof()) exit(0);
            }
            int s = readRange("Substation (0 or 1): ", 0, 1, "Invalid number! Put 0 or 1.");
            int cr = readRange("Critical? (1 = yes, 0 = no): ", 0, 1, "Invalid number! Put 0 or 1.");
            int d = readRange("Demand (W): ", 1, 100000, "Demand must be more than 0!");
            if (editArea(idx, n, s, cr == 1, d)) replan("Area edited: " + n);
        } else if (c == 3) {
            if (areaCount == 0) { cout << "No areas to delete.\n"; continue; }
            int idx = readRange("Area number to delete (1-" + to_string(areaCount) + "): ", 1, areaCount,
                                "Invalid area number! Choose 1 to " + to_string(areaCount) + ".") - 1;
            if (deleteArea(idx)) replan("Area deleted");
        } else {
            cout << "Invalid option! Choose 0 to 3.\n";
        }
    }
}

// ---- Page 2: Power Network (Sadia) ----
static void pageNetwork() {
    bool old0 = substationFailed[0];         // page e dhukar age substation er obostha
    bool old1 = substationFailed[1];

    pagePowerNetwork();                      // Sadia er graph screen

    // shudhu substation fail/restore hole notun plan
    if (substationFailed[0] != old0 || substationFailed[1] != old1) {
        replan("Substation status changed");
    }
    buildSchedule(maxOffAtOnce);             // area on/off hole schedule abar banao
}

// ---- Page 3: Schedule (Jinnat) ----
static string hourName(int h) {              // 0 -> "12 AM", 18 -> "6 PM"
    int h24 = h % 24;
    int h12 = h24 % 12;
    if (h12 == 0) h12 = 12;
    return to_string(h12) + (h24 < 12 ? " AM" : " PM");
}

// ekta area r off ghonta gula range hishebe: "2 AM - 3 AM, 8 AM - 9 AM"
static string offRanges(int a) {
    string out = "";
    int h = 0;
    while (h < HOURS) {
        if (currentPlan.off[a][h]) {
            int start = h;
            while (h < HOURS && currentPlan.off[a][h]) h++;
            if (out != "") out += ", ";
            out += hourName(start) + " - " + hourName(h);
        } else {
            h++;
        }
    }
    return out;
}

static void pageSchedule() {
    cout << "\n===== PAGE 3 | POWER CUT SCHEDULE =====\n";
    if (currentSupply <= 0) {
        cout << "Supply is not set yet. Go to the main menu -> [6] Set Supply.\n";
        waitEnter();
        return;
    }
    cout << "Supply: " << currentSupply << " W\n";

    cout << "\n";

    for (int i = 0; i < areaCount; i++) {
        double got = (int)(currentPlan.allocated[i] * 10 + 0.5) / 10.0;
        cout << (i + 1) << ". " << areas[i].name
             << (areas[i].critical ? "  [Critical]" : "  [Normal]") << "\n";
        cout << "   Needs " << areas[i].demand << " W, gets " << got << " W\n";

        if (areas[i].critical) {
            cout << "   Power cut: never\n";
        } else if (currentPlan.cutHours[i] == 0) {
            cout << "   Power cut: none\n";
        } else {
            int planned = 0;
            for (int k = 0; k < HOURS; k++) if (currentPlan.off[i][k]) planned++;
            cout << "   Power cut: " << currentPlan.cutHours[i] << " h\n";
            cout << "   Off at: " << (planned == 0 ? "-" : offRanges(i)) << "\n";
            if (planned < currentPlan.cutHours[i])
                cout << "   (only " << planned << " h could be scheduled)\n";
        }
    }

    cout << "\nHour chart (X = off):\n";
    showSchedule();
    cout << "\nGrid tree:\n";
    buildGridTree();
    showGridTree();
    waitEnter();
}

// ---- Page 4: Emergency + Undo (Samia) ----
static void pageEmergency() {
    while (true) {
        cout << "\n===== PAGE 4 | STACK (PLANS) =====\n";
        cout << "Current supply: " << currentSupply << " W"
             << (currentSupply < normalSupply ? "  (EMERGENCY)" : "") << "\n";
        cout << "[1] Check stack (full / empty)\n"
             << "[2] Push plan (save current plan)\n"
             << "[3] Peek plan (see top plan)\n"
             << "[4] Pop plan (undo)\n"
             << "[5] Clear stack\n"
             << "[6] Display stack\n"
             << "[7] Start Emergency (enter new supply)\n"
             << "[8] Total plans saved in stack\n"
             << "[0] Back\n";
        int c = readInt("Select option: ");
        if (c == 0) return;
        if (c == 1) {
            if (isStackEmpty()) cout << "Stack is EMPTY.\n";
            else if (isStackFull()) cout << "Stack is FULL.\n";
            else cout << "Stack has plans (not empty, not full).\n";
        } else if (c == 2) {
            if (currentSupply <= 0) {
                cout << "No plan yet. Set the supply first.\n";
            } else if (isStackFull()) {
                cout << "Stack is full! Cannot push.\n";
            } else {
                Plan top;
                if (peek(top) && top.totalSupply == currentPlan.totalSupply) {
                    cout << "This plan is already saved on top of the stack.\n";
                } else {
                    push(currentPlan);
                    insertLast(0, "Plan pushed: " + to_string(currentPlan.totalSupply) + " W");
                    cout << "Plan pushed.\n";
                }
            }
        } else if (c == 3) {
            Plan top;
            if (peek(top)) {
                cout << "Top plan: " << top.totalSupply << " W\n";
                for (int i = 0; i < areaCount; i++)
                    cout << "   " << areas[i].name << ": " << top.allocated[i]
                         << " W, cut " << top.cutHours[i] << " h\n";
            } else {
                cout << "Stack is empty. No plan to peek.\n";
            }
        } else if (c == 4) {
            Plan old;
            if (pop(old)) {                  // pop() ager plan ta ferot dey
                currentPlan = old;
                currentSupply = currentPlan.totalSupply;
                maxOffAtOnce = (currentSupply < normalSupply) ? 2 : 1;
                insertLast(0, "Undo: old plan restored (" + to_string(currentSupply) + " W)");
                cout << "Old plan restored.\n";
                showSchedule();
            }
        } else if (c == 5) {
            clearStack();
            insertLast(0, "Stack cleared");
            cout << "Stack cleared.\n";
        } else if (c == 6) {
            displayStack();
        } else if (c == 7) {
            if (normalSupply < 2) {
                cout << "Set the normal supply first (main menu -> [6]).\n";
                continue;
            }
            currentSupply = readRange("Emergency supply (W, less than " + to_string(normalSupply) + "): ",
                                      1, normalSupply - 1, "Emergency supply must be less than normal supply!");
            maxOffAtOnce = 2;                // emergency e 2 ta area ek sathe off hote pare
            calculateDistribution(currentSupply);
            buildSchedule(maxOffAtOnce);
            insertLast(0, "Emergency ON: supply " + to_string(currentSupply) + " W");
            cout << "New plan made. Push it (option 2) to save it in the stack.\n";
            showSchedule();
        } else if (c == 8) {
            cout << "Plans saved: " << planCount() << " / " << MAX_STACK_SIZE << "\n";
        } else {
            cout << "Invalid option! Choose 0 to 8.\n";
        }
    }
}

// ---- Page 5: Decision Log (Samia) ----
static void pageLog() {
    cout << "\n===== PAGE 5 | DECISION LOG =====\n";
    displayEvents();
    waitEnter();
}

// ---- Set Supply ----
static void pageSupply() {
    normalSupply = readRange("Total supply (W): ", 1, 100000, "Supply must be more than 0!");
    currentSupply = normalSupply;
    maxOffAtOnce = 1;
    replan("Supply set to " + to_string(currentSupply) + " W");
}

int main() {
    // Sample data
    addArea("Hospital", 0, true, 8);
    addArea("Industry", 1, true, 10);
    addArea("House 1", 0, false, 7);
    addArea("House 2", 0, false, 6);
    addArea("House 3", 1, false, 7);
    addArea("House 4", 1, false, 6);

    buildPowerGraph();
    insertLast(0, "System started (supply not set)");

    while (true) {
        cout << "\n=========== GRIDREWIND | ENERGY CONTROL SYSTEM ===========\n";
        cout << "Supply: " << currentSupply << " W   Areas: " << areaCount << "\n\n";
        cout << "[1] Area Info\n[2] Power Network Map\n[3] Power Cut Schedule\n"
             << "[4] Emergency Mode and Stack\n[5] Decision Log\n[6] Set Supply\n[0] Exit\n";
        int c = readInt("Select option: ");
        if (c == 0) break;
        if (c == 1) pageAreas();
        else if (c == 2) pageNetwork();
        else if (c == 3) pageSchedule();
        else if (c == 4) pageEmergency();
        else if (c == 5) pageLog();
        else if (c == 6) pageSupply();
        else cout << "Please choose 0 to 6.\n";
    }
    cout << "Goodbye!\n";
    return 0;
}
