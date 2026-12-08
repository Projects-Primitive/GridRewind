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

// Add event at the beginning
void insertFirst(int hour, string message);

// Add event at the end
void insertLast(int hour, string message);

// Add event at a position (1 = first)
void insertMiddle(int pos, int hour, string message);

// Remove the first event
void deleteFirst();

// Remove the last event
void deleteLast();

// Remove the event at a position (1 = first)
void deleteMiddle(int pos);

// Show all events
void displayEvents();

#endif
