#include <iostream>
#include "PlanStack.h"
using namespace std;

Plan stackArr[MAX_STACK_SIZE];
int stackTop = -1;           

bool isStackEmpty()
{
    return stackTop == -1;
}

bool isStackFull()
{
    return stackTop == MAX_STACK_SIZE - 1;
}

void push(Plan p)
{
    if (isStackFull())
    {
        cout << "Stack is full!" << endl;
        return;
    }
    stackTop++;                 
    stackArr[stackTop] = p;
}

bool peek(Plan &out)
{
    if (isStackEmpty())
    {
        return false;
    }
    out = stackArr[stackTop];
    return true;
}

bool pop(Plan &current)
{
    if (stackTop < 1)         
    {
        cout << "Nothing to undo!" << endl;
        return false;
    }
    stackTop--;                
    current = stackArr[stackTop]; 
    return true;
}

void clearStack()
{
    stackTop = -1;
}

// DISPLAY top to bottom
void displayStack()
{
    if (isStackEmpty())
    {
        cout << "No plans saved." << endl;
        return;
    }

    for (int i = stackTop; i >= 0; i--)
    {
        cout << "Plan " << i + 1 << " - " << stackArr[i].totalSupply << " W" << endl;
        
        for (int j = 0; j < areaCount; j++)
        {
            cout << "   " << areas[j].name << ": " << stackArr[i].allocated[j]
                 << " W, cut " << stackArr[i].cutHours[j] << " h" << endl;
        }
    }
}
