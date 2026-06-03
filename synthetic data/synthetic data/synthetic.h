#ifndef SYNTHETIC_H
#define SYNTHETIC_H

typedef int listElementType;

/*
----Synthetic Data Generator using Singly Linked List----

Each node contains:
1. info -> integer value
2. next -> pointer to next node

sListType stores address of first node (head)
List is maintained in sorted ascending order
*/

typedef struct nodeType {
    listElementType info;
    struct nodeType *next;
} nodeType;

typedef nodeType* sListType;

/*
1. sListType createList();
   Purpose: Create an empty list
   Precondition: None
   Input: None
   Output: Empty list (NULL)
   Postcondition: List initialized

2. sListType destroyList(sListType sList);
   Purpose: Delete entire list
   Precondition: List exists
   Input: sList
   Output: NULL
   Postcondition: Memory freed

3. sListType insertElement(sListType sList, listElementType newElement);
   Purpose: Insert element in sorted order
   Precondition: List exists
   Input: sList, newElement
   Output: Updated list
   Postcondition: Element inserted correctly

4. void traverseList(sListType sList);
   Purpose: Display list elements
   Precondition: List exists
   Input: sList
   Output: Printed list
   Postcondition: Elements displayed

5. listElementType retrieveElement(sListType sList, listElementType element);
   Purpose: Search element
   Precondition: List exists
   Input: sList, element
   Output: Element or -1 if not found
   Postcondition: Search completed

6. sListType generateSynthetic(sListType sList, int N, int lb, int ub);
   Purpose: Generate N random numbers in range lb..ub
   Precondition: lb < ub
   Input: N, lb, ub
   Output: Updated list
   Postcondition: List filled with synthetic data
*/

sListType createList();
sListType destroyList(sListType sList);
sListType insertElement(sListType sList, listElementType newElement);
void traverseList(sListType sList);
listElementType retrieveElement(sListType sList, listElementType element);
sListType generateSynthetic(sListType sList, int N, int lb, int ub);

#endif