#ifndef PLANSTACK_H
#define PLANSTACK_H

#include "../common.h"

const int MAX_STACK_SIZE = 50;   

bool isStackEmpty();
bool isStackFull();

void push(Plan p);              
bool peek(Plan &out);           
bool pop(Plan &current);         
void clearStack();              
void displayStack();             
int planCount();                 

#endif
