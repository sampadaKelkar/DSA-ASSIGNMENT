/*
----Singly Linear Linked List----

Structure : 
Singly linear linked list is a collection of nodes
Each node has :
1. info -> data of listelementtype
2. next -> pointer to next node
sList is a type sListType which stores address of first node(head). If list is empty == slist is null.
List has elements in sorted ascending order.

------OPERATIONS---------

1. slistType createList();
    Purpose: create a new empty list
    Precondition: none
    Input: none
    Output: sList (sListType)
    Postcondition : an empty list is created (sList = null)

2. slistType destroyList();
    Purpose: delete all nodes from list
    Precondition: sList should exist
    Input: sList of sListType
    Output: sList(sListType)
    Postcondition : all allocated memory is freed and list becomes empty

3. slistType insertElement();
    Purpose: Inserts a new element into list in sorted order
    Precondition: sList should exist
    Input: sList of sListType , and newElement (listElementType) 
    Output: sList of sListType
    Postcondition : new element is inserted at correct position

4. slistType deleteElement();
    Purpose: delete a specified element into list
    Precondition: sList should exist
    Input: sList of sListType , and element(listElementType) 
    Output: sList of sListType
    Postcondition : specified element is deleted

5. void traverseList(sListType sList);
   Purpose : Traverse and display all elements of list
   Precondition : sList should exist
   Input : sList(sListType)
   Output : None
   Postcondition : All elements are displayed in sequence

6. listElementType retrieveElement(sList sList, listElementType element)
   Purpose : Search and retrieve a specific element
   Precondition : sList should exist
   Input : sList (sListType), element (listElementType)
   Output : element (listElementType)
   Postcondition : Element is returned if found, otherwise failure indication
*/

// Code

#ifndef SLIST_H
#define SLIST_H

typedef int listElementType;

typedef struct nodeType{
    listElementType info;
    struct nodeType *next;
}nodeType;

typedef nodeType* sListType;

sListType createList();
sListType destroyList(sListType sList);
sListType insertElement(sListType sList, listElementType newElement);
sListType deleteElement(sListType sList, listElementType element);
void traverseList(sListType sList);
listElementType retrieveElement(sListType sList,listElementType element);

#endif