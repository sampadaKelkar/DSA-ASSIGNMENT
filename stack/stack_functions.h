/*
Author : Sampada Kelkar
date : 12th Jan 2026
================================
STACK - ADT SPECIFICATION
================================
This header file contains the specification of the Stack Abstract Data Type (ADT).

A stack is a last in–first out (LIFO) data structure in which all 
insertions and deletions are restricted to
one end, called the top.
The stack is one of three data structures known collectively as restrictive data structures
 because the operations are restricted to the ends of the structure. 
 The other two are the queue and the deque or double-ended queue.

 Stack is of type stackType which stores address of top node and stores elements of type elementType.
Data Structure:
- data : stores elements
- top : indicates the top elements position in stack
- maxsize : indicates maximum size of stack
*/

/*
   ADT SPECIFICATION: 
------------------------------------------------------------

 1. Operation : stackType CreateStack(maxsize int);
    Purpose   : To create an empty stack
    Precondition  : shouldnot exist
    Input     : none
    Output    : stack[stackType]
    Postcondition : An empty stack is created and initialised with top = -1

------------------------------------------------------------

 2. Operation : destroyStack(stack stackType);
    Purpose   : To deallocate all memory used by stack
    Precondition  : stack exists
    Input     : stack[stackType]
    Output    : stack [stackType]
    Postcondition : Stack is destroyed and memory is freed

------------------------------------------------------------

 3. Operation : pushElement (stack stackType, element elementType)
    Purpose   : To insert an element at the top of the stack
    Precondition  : stack is not full
    Input     : stack[stackType], element[elementType]
    Output    : stack[stackType]
    Postcondition : element is added and top is incremented by 1

------------------------------------------------------------

 4. Operation : PopElement(stack stackType )
    Purpose   : To remove the top element from the stack
    Precondition  : stack is not empty
    Input     : stack[stackType]  
    Output    : stack[stackType]
    Postcondition : top is decremented by 1

------------------------------------------------------------

 5. Operation : Peek(stack stackType)
    Purpose   : To return the top element without removing it actually from the stack
    Precondition  : stack is not empty
    Input     :stack [stackType]
    Output    : element[elementType]
    Postcondition : Stack remains unchanged

------------------------------------------------------------

 6.  Operation : IsEmpty(stack stackType)
    Purpose   : To check whether the stack is empty or not
    Precondition  : stack exists
    Input     : stack [stackType]
    Output    : true if empty, false otherwise
    Postcondition : Stack remains unchanged

------------------------------------------------------------

 7. Operation : IsFull(stack stackType)
    Purpose   : To check whether the stack is full
    Precondition  : stack exists
    Input     : stack[stackType]
    Output    : true if full, false otherwise
    Postcondition : Stack remains unchanged


*/

/*
============================================================
                STACK OPERATIONS SUMMARY
============================================================
CreateStack()   → create empty stack
DestroyStack()  → delete stack
Push()          → insert element
Pop()           → remove element
Peek()          → view top element
IsEmpty()       → check empty condition
IsFull()        → check overflow condition
============================================================
*/


#ifndef STACK_FUNCTIONS_H
#define STACK_FUNCTIONS_H

typedef struct {
    int *data;     // pointer for dynamic array
    int top;
    int maxsize;
} stackType;

// Function prototypes
stackType CreateStack(int maxsize);
void destroyStack(stackType *stack);
void pushElement(stackType *stack, int element);
void popElement(stackType *stack);
int Peek(stackType stack);
int IsEmpty(stackType stack);
int IsFull(stackType stack);
#endif
