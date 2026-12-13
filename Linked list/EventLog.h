#ifndef EVENTLOG_H
#define EVENTLOG_H

#include <string>
using namespace std;

// One event in the history
struct EventNode
{
    int hour;
    string message;
    EventNode* next;
};

// Add event at the end
void insertLast(int hour, string message);

// Show all events
void displayEvents();

#endif
