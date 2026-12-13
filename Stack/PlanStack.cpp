#include <iostream>
#include <string>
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
    if (isStackEmpty())        // kono plan push kora hoyni
    {
        cout << "No plan pushed yet. Please push a plan first ." << endl;
        return false;
    }
    if (stackTop < 1)          // ager kono plan nai
    {
        cout << "Nothing to undo!" << endl;
        return false;
    }
    stackTop--;                // uporer ta bad
    current = stackArr[stackTop];  // notun top
    return true;
}

// Stack e koyta plan ache
int planCount()
{
    return stackTop + 1;
}

void clearStack()
{
    stackTop = -1;
}

// Hour number to AM/PM text (18 = 6 PM)
static string hourName(int h)
{
    int h24 = h % 24;
    int h12 = h24 % 12;
    if (h12 == 0) h12 = 12;
    return to_string(h12) + (h24 < 12 ? " AM" : " PM");
}

// DISPLAY top to bottom
void displayStack()
{
    if (isStackEmpty())
    {
        cout << "No plan pushed yet. Please push a plan first (option 2)." << endl;
        return;
    }

    cout << "Total plans: " << planCount() << " / " << MAX_STACK_SIZE << endl;

    for (int i = stackTop; i >= 0; i--)
    {
        cout << "Plan " << i + 1 << " - " << stackArr[i].totalSupply << " W";
        if (i == stackTop)
        {
            cout << "  <- TOP (current)";
        }
        cout << endl;

        for (int j = 0; j < areaCount; j++)
        {
            cout << "   " << areas[j].name << ": " << stackArr[i].allocated[j]
                 << " W, cut " << stackArr[i].cutHours[j] << " h";

            // Jinnat er schedule theke off hours gula ekshathe joda
            string off = "";
            int h = 0;
            while (h < HOURS)
            {
                if (stackArr[i].off[j][h])
                {
                    int start = h;
                    while (h < HOURS && stackArr[i].off[j][h])
                    {
                        h++;           // off hour er shesh porjonto jao
                    }
                    if (off != "")
                    {
                        off += ", ";
                    }
                    off += hourName(start) + "-" + hourName(h);
                }
                else
                {
                    h++;
                }
            }

            if (off != "")
            {
                cout << "  | off: " << off;
            }
            cout << endl;
        }
    }
}
