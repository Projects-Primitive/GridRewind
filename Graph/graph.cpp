#include "../common.h"  // Shared area and plan information
#include "graph.h"     // Graph module function declarations
#include <cmath>       // round() use korar jonno
#include <queue>       // BFS e queue lagbe
#include <iostream>    // cout, cin
#include <iomanip>     // setw (table er jonno)
#include <vector>      // vector (list)

void calculateDistribution(int totalSupply) {   // Calculates power distribution
    currentPlan.totalSupply = totalSupply;      // Saves the available electricity

    for (int i = 0; i < areaCount; i++)
    {
        currentPlan.allocated[i] = 0;           // Initially no power is allocated
        currentPlan.cutHours[i] = 0;            // Initially no power cut hours
    }

    double remainingSupply = totalSupply;       // Power left (initially 0 no power used)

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
    int totalNormalDemand = 0;  //new varible create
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
            currentPlan.cutHours[i] = (int)round(24.0 * (1.0 - ratio)); //7.2=7 nei round er jonno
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
static bool areaOff[MAX_AREAS];          // true mane ei area ke user off korse

// ========graph making==============

void buildPowerGraph() 
{
    for (int i = 0; i < NODES; i++)      // purono shob connection muchhe felo
        for (int j = 0; j < NODES; j++)
            adj[i][j] = false;

    static int lastAreaCount = -1;       // ager bar koyta area chilo
    if (areaCount != lastAreaCount)      // area list bodlale tobei off gulo muche felo
    {
        for (int i = 0; i < MAX_AREAS; i++)
            areaOff[i] = false;
        lastAreaCount = areaCount;
    }

    nodeCount = 3 + areaCount;           // plant + 2 substation + area gulo

    adj[0][1] = adj[1][0] = true;        // Power Plant <-> Substation 1
    adj[0][2] = adj[2][0] = true;        // Power Plant <-> Substation 2

    // kon area kon substation er under e ase oita dekhe
    for (int i = 0; i < areaCount; i++)
    {
        int sub = 1 + areas[i].substation;       // substation 0 hole node 1, 1 hole node 2
        int node = 3 + i;                        // area i er node number
        adj[sub][node] = adj[node][sub] = true;  // area ke substation er sathe jora
    }
}

//=================BFS=================

// BFS ensure current plant theke substation e jasse kina
static void bfsReach(bool reached[])        // Plant theke BFS, kon node e bijli pouchay
{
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

bool areaHasPower(int areaIndex)            // ekta area e bijli ache kina
{
    if (areaIndex < 0 || areaIndex >= areaCount)
        return false;                       // vul number hole false
    if (areaOff[areaIndex])
        return false;                       // user off korle bijli nai
    bool reached[NODES];//BFS ER list rakhar jonno khata
    bfsReach(reached);                      // BFS chalao
    return reached[3 + areaIndex];          // area er node (3 + number) e pouchale true
}

//===================DFS=================

//DFS-depth first search...failed substation er under e kon kon area ase? 
static void dfsCollect(int u, bool visited[], vector<int> &out)
{
    visited[u] = true;                          // ei node dekha hoye gelo
    for (int v = 0; v < nodeCount; v++)         // u er shob protibeshi dekho
    {
        if (adj[u][v] && !visited[v] && v >= 3) // taar ache, notun, ar eta area (node 3 theke)
        {
            out.push_back(v - 3);               // place er number list e rakho
            dfsCollect(v, visited, out);        // recursion..function ke abr call koetese(DFS)
        }
    }
}

//==================substation fail====================

void failSubstation(int s)              // s = 0 mane Substation 1, s = 1 mane Substation 2
{
    if (substationFailed[s])           // already fail hole abar korar dorkar nai
    {
        cout << "Substation " << s + 1 << " is already failed.\n";
        return;
    }
    substationFailed[s] = true;                 // substation ke fail mark koro

    bool visited[NODES];   //DFS er jonno ekta khata banano
    for (int k = 0; k < NODES; k++)
        visited[k] = false;                     // kono node dekha hoyni
        
        visited[0] = true;                      // Plant e jeno abar na jay

    vector<int> lost;                           // dark hoa area gulor list
    dfsCollect(1 + s, visited, lost);  // fail substation theke DFS shuru kore area khuje lost list e rakha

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

//=======restore substation=============

void restoreSubstation(int s)                // fail hoa substation thik kora
{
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
            if (areas[i].substation != s) //oi substation er area kina jodi true hoi then condition work
                continue;
            cout << "       |-- " << left << setw(12) << areas[i].name
                 << setw(10) << (areas[i].critical ? "Critical" : "Normal")
                 << setw(8) << (to_string(areas[i].demand) + " W")
                 << (areaHasPower(i) ? "ON" : "DARK") << "\n";   // BFS: bijli ache kina
        }
    }
}

// ---------- Kon area koto bijli pelo ----------
void showDistributionSummary()
{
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

// ---------- Ekta area ke on/off kora ----------
void turnArea(bool off) {                       // off = true hole off, false hole on
    cout << "Places:\n";
    for (int i = 0; i < areaCount; i++)         // shob area er nam dekhao
        cout << "  - " << areas[i].name << "\n";
    cout << "Choose place: ";
    string name;
    getline(cin, name);                         // user area er nam likhbe

    int idx = -1;
    for (int i = 0; i < areaCount; i++)         // nam milaye area khuje ber koro
        if (areas[i].name == name)
            idx = i;

    if (idx == -1)
    {
        cout << "Invalid place name!\n";        // ei nam er kono area nai
        return;
    }

    if (off)
    {
        if (!areaHasPower(idx))                 // age thekei bijli nai
        {
            cout << name << " is already dark.\n";
            return;
        }
        areaOff[idx] = true;
        cout << name << " turned OFF.\n";
    }
    else
    {
        if (!areaOff[idx])                      // user off kore nai
        {
            if (areaHasPower(idx))
                cout << name << " is already ON.\n";
            else
                cout << name << " is dark because its substation failed.\n";
            return;
        }
        areaOff[idx] = false;
        cout << name << " turned ON.\n";
    }
    calculateDistribution(currentPlan.totalSupply);   // bijli abar bhag koro
}

// ---------- Page 2: Power Network ----------
void pagePowerNetwork() {
    while (true)
    {
        cout << "\n===== PAGE 2 | POWER NETWORK MAP =====\n\n";
        showNetworkMap();

        cout << "\nPower distribution (Critical first, the rest by demand):\n";
        showDistributionSummary();

        cout << "\n[1] Fail Substation 1" << endl;
        cout << "[2] Fail Substation 2\n";
        cout << "[3] Restore Substation 1" << endl;
        cout << "[4] Restore Substation 2\n";
        cout << "[5] Turn OFF an area" << endl;
        cout << "[6] Turn ON an area" << endl;
        cout << "[0] Back\n";
        cout << "Select an option: ";

        string line;
        if (!getline(cin, line))
            return;
        if (line == "0")
            return;
        if (line == "1" || line == "2")
            failSubstation(stoi(line) - 1);          // 1, 2 -> substation 0, 1 fail
        else if (line == "3" || line == "4")
            restoreSubstation(stoi(line) - 3);       // 3, 4 -> substation 0, 1 thik
        else if (line == "5")
            turnArea(true);
        else if (line == "6")
            turnArea(false);
        else
            cout << "Please enter a number from 0 to 6.\n";
    }
}