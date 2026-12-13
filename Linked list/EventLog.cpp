#include <iostream>
#include "EventLog.h"
using namespace std;

EventNode* head = NULL;

// Add event at the end
void insertLast(int hour, string message)
{
    EventNode* newNode = new EventNode;
    newNode->hour = hour;
    newNode->message = message;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
        return;
    }

    EventNode* temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Show all events
void displayEvents()
{
    if (head == NULL)
    {
        cout << "No events yet." << endl;
        return;
    }

    EventNode* temp = head;
    int number = 1;             // serial number of log event
    while (temp != NULL)
    {
        cout << "[" << number << "] " << temp->message << endl;
        temp = temp->next;
        number++;
    }
}
