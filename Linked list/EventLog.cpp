#include <iostream>
#include "EventLog.h"
using namespace std;

EventNode* head = NULL;

// Add event at the beginning
void insertFirst(int hour, string message)
{
    EventNode* newNode = new EventNode;
    newNode->hour = hour;
    newNode->message = message;

    newNode->next = head;
    head = newNode;
}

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

// Add event at a position (1 based linked list)
void insertMiddle(int pos, int hour, string message)
{
    if (pos <= 1 || head == NULL)
    {
        insertFirst(hour, message);
        return;
    }

    EventNode* newNode = new EventNode;
    newNode->hour = hour;
    newNode->message = message;

    EventNode* temp = head;
    for (int i = 1; i < pos - 1 && temp->next != NULL; i++)
    {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Remove the first event
void deleteFirst()
{
    if (head == NULL)
    {
        cout << "No events to delete!" << endl;
        return;
    }

    EventNode* temp = head;
    head = head->next;
    delete temp;
}

// Remove the last event
void deleteLast()
{
    if (head == NULL)
    {
        cout << "No events to delete!" << endl;
        return;
    }

    if (head->next == NULL)
    {
        delete head;
        head = NULL;
        return;
    }

    EventNode* prev = NULL;
    EventNode* curr = head;

    while (curr->next != NULL)
    {
        prev = curr;
        curr = curr->next;
    }

    prev->next = NULL;
    delete curr;
}

// Remove the event at a position (1 based linked list)
void deleteMiddle(int pos)
{
    if (head == NULL)
    {
        cout << "No events to delete!" << endl;
        return;
    }

    if (pos <= 1)
    {
        deleteFirst();
        return;
    }

    EventNode* temp = head;
    for (int i = 1; i < pos - 1 && temp->next != NULL; i++)
    {
        temp = temp->next;
    }

    if (temp->next == NULL)
    {
        cout << "Position not found!" << endl;
        return;
    }

    EventNode* del = temp->next;
    temp->next = del->next;
    delete del;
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
