/* ADT SPECIFICATION:
12/01/2026 
------------------------------------------------------------

 1. Operation : stackType CreateStack(maxsize int);
    Purpose   : To create an empty stack
    Precondition  :stack shouldnot exist
    Input     : none
    Output    : stack [stackType]
    Postcondition : An empty stack is created and initialised with top = -1

------------------------------------------------------------

 2. Operation : void destroyStack(stack stackType);
    Purpose   : To deallocate all memory used by stack
    Precondition  : stack exists
    Input     : stack [stackType]
    Output    : stack [stackType] 
    Postcondition : Stack is destroyed and memory is freed

------------------------------------------------------------

 3. Operation : void pushElement (stack stackType, element elementType)
    Purpose   : To insert an element at the top of the stack
    Precondition  : stack is not full
    Input     : stack[stackType], element[elementType]
    Output    : stack[stackType]
    Postcondition : element is added and top is incremented by 1

------------------------------------------------------------

 4. Operation : PopElement(stack stackType )
    Purpose   : To remove the top element from the stack
    Precondition  : stack is not empty
    Input     : stack [stackType]  
    Output    : stack [stackType]
    Postcondition : top is decremented by 1

------------------------------------------------------------

 5. Operation : Peek(stack stackType)
    Purpose   : To return the top element without removing it actually from the stack
    Precondition  : stack is not empty
    Input     :stack [stackType]
    Output    : element [elementType]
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
    Input     : stack [stackType]
    Output    : true if full, false otherwise
    Postcondition : Stack remains unchanged
*/

#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void *data;        // generic data pointer
    int top;
    int maxsize;
    size_t elementSize;
} stackType;

/* ADT Operations */
stackType CreateStack(int maxsize, size_t elementSize);
void destroyStack(stackType *s);

int IsEmpty(stackType *s);
int IsFull(stackType *s);

void pushElement(stackType *s, void *element);
void popElement(stackType *s);
void peek(stackType *s);

#endif
