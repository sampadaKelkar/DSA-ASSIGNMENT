#include "stack_functions.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
/* Create Stack */
stackType CreateStack(int maxsize, size_t elementSize) {
    stackType s;
    s.maxsize = maxsize;
    s.top = -1;
    s.elementSize = elementSize;
    s.data = malloc(maxsize * elementSize);
    return s;
}

/* Destroy Stack */
void destroyStack(stackType *s) {
    free(s->data);
    s->data = NULL;
    s->top = -1;
    s->maxsize = 0;
}

/* Is Empty */
int IsEmpty(stackType *s) {
    return (s->top == -1);
}

/* Is Full */
int IsFull(stackType *s) {
    return (s->top == s->maxsize - 1);
}

/* Push */
void pushElement(stackType *s, void *element) {
    if (IsFull(s)) {
        printf("Stack Overflow\n");
        return;
    }
    s->top++;
    memcpy((char*)s->data + s->top * s->elementSize,
           element,
           s->elementSize);
    printf("Element pushed successfully\n");
}

/* Pop */
void popElement(stackType *s) {
    if (IsEmpty(s)) {
        printf("Stack Underflow\n");
        return;
    }
    s->top--;
    printf("Element popped successfully\n");
}

/* Peek */
void peek(stackType *s) {
    if (IsEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Top element: ");

    if (s->elementSize == sizeof(int)) {
        printf("%d\n", *(int*)((char*)s->data + s->top * s->elementSize));
    }
    else if (s->elementSize == sizeof(char)) {
        printf("%c\n", *(char*)((char*)s->data + s->top * s->elementSize));
    }
    else {
        printf("%s\n", (char*)((char*)s->data + s->top * s->elementSize));
    }
}
