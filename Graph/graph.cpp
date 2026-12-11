#include "../common.h"  // Root folder theke shared data access  // Shared area and plan information
#include "graph.h"   // Graph module function declarations
#include <cmath>  // round() use korar jonno
#include <queue>   // BFS e queue lagbe, pore use hobe
#include <iostream>   // cout diye screen e likhar jonno
#include <vector>     // vector (list) use korar jonno
#include <cstdio>     // snprintf (5.9 W likhar jonno)
#include <ctime>      // ekhon koyta baje seta jante
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>   // Windows e rong ar UTF-8 chalu korar jonno
#endif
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
const string GREEN_C  = "\033[32m";   // sobuj  = bijli ache
const string RED_C    = "\033[31m";   // lal    = dark / fail
const string ORANGE_C = "\033[33m";   // holud  = Critical area
const string BLUE_C   = "\033[36m";   // neel   = Normal area
const string RESET_C  = "\033[0m";    // rong bondho

static void enableColors() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);                   // UTF-8, jate box er chinho thik dekhay
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | 0x0004);        // ANSI rong chalu
#endif
}

const string PURPLE_C = "\033[35m";   // beguni = heading
const string GREY_C   = "\033[90m";   // dhusor = chhoto lekha

static int visLen(const string &s) {            // rong er code bad diye lekhar akhar gone
    int n = 0;
    for (size_t i = 0; i < s.size();)
    {
        unsigned char c = s[i];
        if (c == 0x1B)                           // rong er code, eta gona jabe na
        {
            while (i < s.size() && s[i] != 'm') i++;
            i++;
            continue;
        }
        if ((c & 0xC0) != 0x80) n++;             // ┌ ● er moto akharo ekta
        i++;
    }
    return n;
}

static string padR(const string &s, int w) {    // dan dike faka diye width ta thik kore
    int v = visLen(s);
    return v >= w ? s : s + string(w - v, ' ');
}

static string repeatStr(const string &s, int n) {   // ekta jinis n bar likhe
    string r;
    for (int i = 0; i < n; i++) r += s;
    return r;
}

static string fmtW(double w) {                  // 5.923 -> "5.9 W"
    char b[32];
    snprintf(b, sizeof(b), "%.1f W", w);
    return b;
}

static string areaLineText(int i, bool last, const string &lineColor) {   // ekta area er line (string)
    bool power = areaHasPower(i);               // BFS: bijli ache kina
    string s = "    " + lineColor + (last ? "└─" : "├─") + RESET_C + " ";
    s += (power ? GREEN_C : RED_C) + string("●") + RESET_C + " ";
    s += padR(areas[i].name, 11);
    s += (areas[i].critical ? ORANGE_C + padR("CRITICAL", 9) : BLUE_C + padR("NORMAL", 9)) + RESET_C;
    string d = to_string(areas[i].demand) + " W";
    s += string(6 - (int)d.size(), ' ') + d + " ";
    s += (power ? GREEN_C + string("ON") : RED_C + string("DARK")) + RESET_C;
    return s;
}

static vector<string> substationColumn(int s) {  // ekta substation er box + tar area gulo
    vector<string> L;
    bool failed = substationFailed[s];
    string bc = failed ? RED_C : GREEN_C;        // fail hole lal, nahole sobuj
    string status = (failed ? RED_C + string("● FAILED") : GREEN_C + string("● ACTIVE")) + RESET_C;
    string name = "SUBSTATION " + to_string(s + 1);

    L.push_back(bc + "┌" + repeatStr("─", 22) + "┴" + repeatStr("─", 21) + "┐" + RESET_C);
    L.push_back(bc + "│" + RESET_C + " " + padR(name, 20) + string(14, ' ') + status + " " + bc + "│" + RESET_C);
    L.push_back(bc + "└" + repeatStr("─", 3) + "┬" + repeatStr("─", 40) + "┘" + RESET_C);

    int count = 0;                               // ei substation e koyta area
    for (int i = 0; i < areaCount; i++)
        if (areas[i].substation == s) count++;

    int shown = 0;
    for (int i = 0; i < areaCount; i++)
    {
        if (areas[i].substation != s) continue;
        shown++;
        L.push_back(areaLineText(i, shown == count, bc));
    }
    if (count == 0) L.push_back("    " + bc + "└─" + RESET_C + " (no areas connected)");
    return L;
}

void showNetworkMap() {                          // pura network map print kore
    enableColors();
    string plant = "◆ POWER PLANT  " + to_string(currentPlan.totalSupply) + " W";
    int v = visLen(plant);
    int left = (28 - v) / 2;
    string mid = string(left, ' ') + plant + string(28 - v - left, ' ');

    cout << string(33, ' ') << PURPLE_C << "┌" << repeatStr("─", 28) << "┐" << RESET_C << "\n";
    cout << string(33, ' ') << PURPLE_C << "│" << RESET_C << mid << PURPLE_C << "│" << RESET_C << "\n";
    cout << string(33, ' ') << PURPLE_C << "└" << repeatStr("─", 14) << "┬" << repeatStr("─", 13) << "┘" << RESET_C << "\n";
    cout << string(48, ' ') << PURPLE_C << "│" << RESET_C << "\n";

    string lc = substationFailed[0] ? RED_C : GREEN_C;
    string rc = substationFailed[1] ? RED_C : GREEN_C;
    cout << string(23, ' ') << lc << "┌" << repeatStr("─", 24) << PURPLE_C << "┴" << rc << repeatStr("─", 24) << "┐" << RESET_C << "\n";
    cout << string(23, ' ') << lc << "│" << RESET_C << string(49, ' ') << rc << "│" << RESET_C << "\n";

    vector<string> L = substationColumn(0);      // bam dik
    vector<string> R = substationColumn(1);      // dan dik
    size_t rows = L.size() > R.size() ? L.size() : R.size();
    for (size_t r = 0; r < rows; r++)
    {
        string a = r < L.size() ? L[r] : "";
        string b = r < R.size() ? R[r] : "";
        cout << padR(a, 46) << "    " << b << "\n";
    }
    cout << "\n  " << GREEN_C << "● ON / ACTIVE" << RESET_C << "   " << RED_C << "● DARK / FAILED" << RESET_C
         << "   " << ORANGE_C << "CRITICAL" << RESET_C << " = never cut   " << BLUE_C << "NORMAL" << RESET_C
         << " = shares what is left\n";
}

static string makeBar(double ratio, int width, const string &color) {   // ████░░░░
    if (ratio < 0) ratio = 0;
    if (ratio > 1) ratio = 1;
    int filled = (int)(ratio * width + 0.5);
    return color + repeatStr("█", filled) + GREY_C + repeatStr("░", width - filled) + RESET_C;
}

void showDistributionSummary() {                 // kon area koto bijli pelo
    cout << GREY_C << "  " << padR("AREA", 13) << padR("TYPE", 10) << padR("SHARE OF DEMAND", 27)
         << padR("POWER", 16) << "CUT" << RESET_C << "\n";
    for (int i = 0; i < areaCount; i++)
    {
        bool power = areaHasPower(i);
        double ratio = areas[i].demand > 0 ? currentPlan.allocated[i] / areas[i].demand : 0;
        string col = !power ? RED_C : (ratio >= 0.999 ? GREEN_C : ORANGE_C);   // lal / sobuj / komola
        string cut = areas[i].critical ? "never" : (!power ? "dark" : to_string(currentPlan.cutHours[i]) + " h");
        string type = areas[i].critical ? ORANGE_C + string("CRITICAL") + RESET_C : BLUE_C + string("NORMAL") + RESET_C;
        cout << "  " << padR(areas[i].name, 13) << padR(type, 10)
             << padR(makeBar(ratio, 20, col) + " " + to_string((int)(ratio * 100 + 0.5)) + "%", 27)
             << padR(fmtW(currentPlan.allocated[i]) + " / " + to_string(areas[i].demand) + " W", 16)
             << cut << "\n";
    }
}

static void sectionTitle(const string &t) {      // "── Heading ─────────"
    cout << "\n" << PURPLE_C << "── " << RESET_C << t << " " << GREY_C
         << repeatStr("─", 95 - (int)t.size()) << RESET_C << "\n";
}

static int readChoice(int lo, int hi) {          // menu number nao, vul hole abar jiggesh koro
    while (true)
    {
        cout << PURPLE_C << "  ▶ Select option: " << RESET_C;
        string line;
        if (!getline(cin, line)) return 0;       // input shesh hole bahire jao
        try {
            size_t used = 0;
            int x = stoi(line, &used);
            if (used == line.size() && x >= lo && x <= hi) return x;
        } catch (...) {}
        cout << RED_C << "  Please enter a number from " << lo << " to " << hi << "." << RESET_C << "\n";
    }
}

void pagePowerNetwork() {                        // PAGE 2: puro screen + menu
    enableColors();
    while (true)
    {
        cout << "\033[2J\033[H";                 // screen porishkar
        string title = " PAGE 2  |  POWER NETWORK MAP";
        string owner = "Owner: Sadia  |  DSA: Graph ";
        cout << PURPLE_C << "╔" << repeatStr("═", 98) << "╗\n"
             << "║" << RESET_C << title << string(98 - (int)title.size() - (int)owner.size(), ' ') << owner
             << PURPLE_C << "║\n╚" << repeatStr("═", 98) << "╝" << RESET_C << "\n\n";

        showNetworkMap();

        sectionTitle("POWER DISTRIBUTION  (Critical first, the rest by demand)");
        showDistributionSummary();

        sectionTitle("PEAK HOUR SHIELD");
        time_t t = time(nullptr);
        bool now = isPeakHour(localtime(&t)->tm_hour);
        cout << "  " << (now ? BLUE_C + string("● ACTIVE NOW") : GREY_C + string("○ Standby")) << RESET_C
             << GREY_C << "   No power cut from " << RESET_C << "18:00 to 22:00"
             << GREY_C << ". Cuts are placed only outside these hours." << RESET_C << "\n\n";

        cout << "  " << PURPLE_C << "[1]" << RESET_C << " Fail Substation 1   " << PURPLE_C << "[2]" << RESET_C
             << " Fail Substation 2   " << PURPLE_C << "[3]" << RESET_C << " Restore Substation 1   " << PURPLE_C
             << "[4]" << RESET_C << " Restore Substation 2   " << PURPLE_C << "[0]" << RESET_C << " Back\n\n";

        int c = readChoice(0, 4);
        if (c == 0) return;
        cout << "\n";
        if (c <= 2) failSubstation(c - 1);       // 1, 2 -> substation 0, 1 fail
        else restoreSubstation(c - 3);           // 3, 4 -> substation 0, 1 thik

        cout << GREY_C << "\n  Press ENTER to continue..." << RESET_C;
        string wait;
        getline(cin, wait);
    }
}