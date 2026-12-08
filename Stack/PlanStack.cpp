#include <iostream>
#include "PlanStack.h"
using namespace std;

Plan stackArr[MAX_STACK_SIZE];
int stackTop = -1;

// Returns true if no plan is saved
bool isStackEmpty()
{
    return stackTop == -1;
}

// Returns true if no more plans can be saved
bool isStackFull()
{
    return stackTop == MAX_STACK_SIZE - 1;
}

// Save a plan on top of the stack
void push(Plan p)
{
    if (isStackFull())
    {
        cout << " Stack is full! " << endl;
        return;
    }
    stackTop++;
    stackArr[stackTop] = p;
}

// Remove the last saved plan and give it back through 'out' (undo)
// Returns false if there is nothing to undo
bool pop(Plan &out)
{
    if (isStackEmpty())
    {
        cout << " Nothing to undo! " << endl;
        return false;
    }
    out = stackArr[stackTop];
    stackTop--;
    return true;
}
