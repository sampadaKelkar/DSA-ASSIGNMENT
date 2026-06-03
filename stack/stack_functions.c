#include <stdio.h>
#include <stdlib.h>
#include "stack_functions.h"

// Create an empty stack with given maxsize
stackType CreateStack(int maxsize) {
    stackType stack;
    stack.top = -1;
    stack.maxsize = maxsize;
    stack.data = (int*)malloc(maxsize * sizeof(int)); // Allocate memory
    return stack;
}

// Destroy the stack and free memory
void destroyStack(stackType *stack) {
    free(stack->data);
}


// Insert element at the top
void pushElement(stackType *stack, int element) {
    if (!IsFull(*stack)) {
        stack->top++;
        stack->data[stack->top] = element;
        printf("Element %d pushed to stack.\n", element);
    } else {
        printf("Stack Overflow! Cannot push %d\n", element);
    }
}

// Remove element from top
void popElement(stackType *stack) {
    if (!IsEmpty(*stack)) {
        int removed = stack->data[stack->top];
        stack->top--;
        printf("Element %d popped from stack.\n", removed);
    } else {
        printf("Stack Underflow! Nothing to pop.\n");
    }
}

// Return top element without removing
int Peek(stackType stack) {
    if (!IsEmpty(stack)) {
        return stack.data[stack.top];
    } else {
        printf("Stack is empty!\n");
        return -1; // error code
    }
}

// Check if stack is empty
int IsEmpty(stackType stack) {
    return stack.top == -1;
}

// Check if stack is full
int IsFull(stackType stack) {
    return stack.top == stack.maxsize - 1;
}
