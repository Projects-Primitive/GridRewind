#ifndef GRAPH_H
#define GRAPH_H

void buildPowerGraph();
// Plant -> Substation -> Areas graph create korbe

void failSubstation(int s);
// Substation fail hole affected areas identify korbe

void calculateDistribution(int totalSupply);
// Critical areas first, then Normal areas e power distribute korbe

bool isPeakHour(int hour);
// 6 PM theke 10 PM porjonto peak hour check korbe

void buildPowerGraph();
bool areaHasPower(int areaIndex);
void failSubstation(int s);
bool isPeakHour(int hour);
void restoreSubstation(int s);
void showNetworkMap();
void showDistributionSummary();
void pagePowerNetwork();
#endif