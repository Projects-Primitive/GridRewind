#ifndef PLANSTACK_H
#define PLANSTACK_H

#include "../common.h"

const int MAX_STACK_SIZE = 50;

// Returns true if no plan is saved
bool isStackEmpty();

// Returns true if no more plans can be saved
bool isStackFull();

// Save a plan on top of the stack
void push(Plan p);

// Remove the last saved plan and give it back through 'out' (undo)
// Returns false if there is nothing to undo
bool pop(Plan &out);

#endif
