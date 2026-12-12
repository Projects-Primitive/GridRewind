#include "../common.h"  // Shared area and plan information
#include "graph.h"     // Graph module function declarations
#include <cmath>       // round() use korar jonno
#include <queue>       // BFS e queue lagbe
#include <iostream>    // cout, cin
#include <iomanip>     // setw (table er jonno)
#include <vector>      // vector (list)
#include <ctime>       // ekhon koyta baje seta jante
void calculateDistribution(int totalSupply) {   // Calculates power distribution
    currentPlan.totalSupply = totalSupply;      // Saves the available electricity

    for (int i = 0; i < areaCount; i++)
    {
        currentPlan.allocated[i] = 0;           // Initially no power is allocated
        currentPlan.cutHours[i] = 0;            // Initially no power cut hours
    }

    double remainingSupply = totalSupply;       // Power left (double, jate 5.9 W thakte pare)

    // 1) Critical area (jader bijli ache) age power pabe
    for (int i = 0; i < areaCount; i++)
    {
        if (areas[i].critical && areaHasPower(i))
        {
            double give = areas[i].demand;      // Chai full demand
            if (give > remainingSupply)
                give = remainingSupply;         // Supply kom hole jotota ache totoi
            currentPlan.allocated[i] = give;
            remainingSupply -= give;
        }
    }

    // 2) Normal area (jader bijli ache) er total demand
    int totalNormalDemand = 0;
    for (int i = 0; i < areaCount; i++)
    {
        if (!areas[i].critical && areaHasPower(i))
            totalNormalDemand += areas[i].demand;
    }

    // 3) Demand onujayi bhag (leftover er jhamela nai, karon double)
    if (totalNormalDemand > 0)
    {
        for (int i = 0; i < areaCount; i++)
        {
            if (!areas[i].critical && areaHasPower(i))
            {
                if (remainingSupply >= totalNormalDemand)
                    currentPlan.allocated[i] = areas[i].demand;   // jothesto bijli, full demand
                else
                    currentPlan.allocated[i] =
                        areas[i].demand * remainingSupply / totalNormalDemand;
            }
        }
    }

    // 4) Cut hours = 24 * (1 - allocated / demand)
    for (int i = 0; i < areaCount; i++)
    {
        if (!areas[i].critical && areaHasPower(i) && areas[i].demand > 0)
        {
            double ratio = currentPlan.allocated[i] / areas[i].demand;
            currentPlan.cutHours[i] = (int)round(24.0 * (1.0 - ratio));
        }
    }

    // 5) Schedule muche fela (notun schedule pore banabe)
    for (int i = 0; i < areaCount; i++)
        for (int h = 0; h < HOURS; h++)
            currentPlan.off[i][h] = false;
}
static const int NODES = 3 + MAX_AREAS;  // 0=Plant, 1=Sub1, 2=Sub2, 3 theke area
static bool adj[NODES][NODES];           // adj[a][b] true mane a ar b er moddhe taar ache
static int nodeCount = 3;                // ekhon koyta node ache

void buildPowerGraph() {
    for (int i = 0; i < NODES; i++)      // purono shob connection muchhe felo
        for (int j = 0; j < NODES; j++)
            adj[i][j] = false;

    nodeCount = 3 + areaCount;           // plant + 2 substation + area gulo

    adj[0][1] = adj[1][0] = true;        // Power Plant <-> Substation 1
    adj[0][2] = adj[2][0] = true;        // Power Plant <-> Substation 2

    for (int i = 0; i < areaCount; i++)
    {
        int sub = 1 + areas[i].substation;       // substation 0 hole node 1, 1 hole node 2
        int node = 3 + i;                        // area i er node number
        adj[sub][node] = adj[node][sub] = true;  // area ke substation er sathe jora
    }
}
static void bfsReach(bool reached[]) {      // Plant theke BFS, kon node e bijli pouchay
    for (int k = 0; k < NODES; k++)
        reached[k] = false;                 // shuru te kono node e bijli nai

    queue<int> q;                           // BFS er queue
    reached[0] = true;                      // Power Plant e bijli ache
    q.push(0);                              // Plant theke shuru

    while (!q.empty())                      // queue khali na hoa porjonto cholo
    {
        int u = q.front();                  // queue er shamner node nao
        q.pop();                            // oita queue theke bad dao

        for (int v = 0; v < nodeCount; v++) // u er shob protibeshi dekho
        {
            if (!adj[u][v] || reached[v])   // taar nai, ba already dekha hoyeche
                continue;

            if ((v == 1 || v == 2) && substationFailed[v - 1])
                continue;                   // fail hoa substation e bijli pouchabe na

            reached[v] = true;              // ei node e bijli pouchalo
            q.push(v);                      // ekhan theke porer protibeshi dekhbo
        }
    }
}

bool areaHasPower(int areaIndex) {          // ekta area e bijli ache kina
    if (areaIndex < 0 || areaIndex >= areaCount)
        return false;                       // vul number hole false
    bool reached[NODES];
    bfsReach(reached);                      // BFS chalao
    return reached[3 + areaIndex];          // area er node (3 + number) e pouchale true
}
static void dfsCollect(int u, bool visited[], vector<int> &out) {
    visited[u] = true;                          // ei node dekha hoye gelo
    for (int v = 0; v < nodeCount; v++)         // u er shob protibeshi dekho
    {
        if (adj[u][v] && !visited[v] && v >= 3) // taar ache, notun, ar eta area (node 3 theke)
        {
            out.push_back(v - 3);               // area er number list e rakho
            dfsCollect(v, visited, out);        // ekhan theke abar gobhire jao (DFS)
        }
    }
}

void failSubstation(int s) {                    // s = 0 mane Substation 1, s = 1 mane Substation 2
    if (substationFailed[s])                    // already fail hole abar korar dorkar nai
    {
        cout << "Substation " << s + 1 << " is already failed.\n";
        return;
    }
    substationFailed[s] = true;                 // substation ke fail mark koro

    bool visited[NODES];
    for (int k = 0; k < NODES; k++)
        visited[k] = false;                     // kono node dekha hoyni
    visited[0] = true;                          // Plant e jeno abar na jay

    vector<int> lost;                           // dark hoa area gulor list
    dfsCollect(1 + s, visited, lost);           // fail substation theke DFS shuru

    cout << "Substation " << s + 1 << " FAILED. Dark areas:\n";
    for (size_t k = 0; k < lost.size(); k++)    // list ta print koro
    {
        cout << "  - " << areas[lost[k]].name;
        if (areas[lost[k]].critical)
            cout << " (CRITICAL)";              // critical hole alada kore likho
        cout << "\n";
    }

    calculateDistribution(currentPlan.totalSupply);   // bijli abar bhag koro
}
bool isPeakHour(int hour) {                     // ei ghonta ki peak hour (6 PM theke 10 PM)?
    return hour >= 18 && hour < 22;             // 18, 19, 20, 21 ghonta e true
}

void restoreSubstation(int s) {                 // fail hoa substation thik kora
    if (!substationFailed[s])                   // age theke thik thakle kichu korar nai
    {
        cout << "Substation " << s + 1 << " is already working.\n";
        return;
    }
    substationFailed[s] = false;                // substation abar chalu
    cout << "Substation " << s + 1 << " restored.\n";
    calculateDistribution(currentPlan.totalSupply);   // bijli abar bhag koro
}

// ---------- Network map (plain text, tree-r moto) ----------
void showNetworkMap() {
    cout << "POWER PLANT (" << currentPlan.totalSupply << " W)\n";
    for (int s = 0; s < 2; s++)                       // duita substation
    {
        cout << "  |-- Substation " << s + 1
             << (substationFailed[s] ? "  [FAILED]" : "  [ACTIVE]") << "\n";
        for (int i = 0; i < areaCount; i++)           // oi substation er area gulo
        {
            if (areas[i].substation != s)
                continue;
            cout << "       |-- " << left << setw(12) << areas[i].name
                 << setw(10) << (areas[i].critical ? "Critical" : "Normal")
                 << setw(8) << (to_string(areas[i].demand) + " W")
                 << (areaHasPower(i) ? "ON" : "DARK") << "\n";   // BFS: bijli ache kina
        }
    }
}

// ---------- Kon area koto bijli pelo ----------
void showDistributionSummary() {
    cout << left << setw(13) << "Area" << setw(10) << "Type" << setw(9) << "Demand"
         << setw(11) << "Received" << "Cut hours\n";
    for (int i = 0; i < areaCount; i++)
    {
        cout << left << setw(13) << areas[i].name
             << setw(10) << (areas[i].critical ? "Critical" : "Normal")
             << setw(9) << areas[i].demand
             << setw(11) << fixed << setprecision(1) << currentPlan.allocated[i];
        if (areas[i].critical)
            cout << "never";
        else if (!areaHasPower(i))
            cout << "dark";
        else
            cout << currentPlan.cutHours[i] << " h";
        cout << "\n";
    }
    cout << defaultfloat << setprecision(6);       // setting ager obosthay ferot (onno module er jonno)
}

// ---------- Page 2: Power Network ----------
void pagePowerNetwork() {
    while (true)
    {
        cout << "\n===== PAGE 2 | POWER NETWORK MAP =====\n\n";
        showNetworkMap();

        cout << "\nPower distribution (Critical first, the rest by demand):\n";
        showDistributionSummary();

        time_t t = time(nullptr);
        bool now = isPeakHour(localtime(&t)->tm_hour);   // ekhon peak hour kina
        cout << "\nPeak Hour Shield: " << (now ? "ACTIVE NOW" : "Standby")
             << " (no power cut from 18:00 to 22:00)\n";

        cout << "\n[1] Fail Substation 1   [2] Fail Substation 2\n"
             << "[3] Restore Substation 1   [4] Restore Substation 2   [0] Back\n";
        cout << "Select option: ";
        string line;
        if (!getline(cin, line))
            return;
        if (line == "0")
            return;
        if (line == "1" || line == "2")
            failSubstation(stoi(line) - 1);          // 1, 2 -> substation 0, 1 fail
        else if (line == "3" || line == "4")
            restoreSubstation(stoi(line) - 3);       // 3, 4 -> substation 0, 1 thik
        else
            cout << "Please enter a number from 0 to 4.\n";
    }
}