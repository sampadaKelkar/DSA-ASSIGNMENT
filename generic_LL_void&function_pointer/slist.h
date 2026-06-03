/*
File name: slist.h
Description: Header file for generic singly linked list using void pointers and function pointers.
Author: Sampada Kelkar
Date: 22/12/25

Theory:
A generic singly linked list allows storage of elements of any data type.
Since C does not support generics natively, this is achieved using void pointers
along with function pointers.

Void Pointer:
A void pointer (void *) can store the address of any data type.
Typecasting is required while accessing the actual data.

Function Pointer:
Function pointers are used to perform data-type-specific operations such as:
- Printing data
- Comparing data
- Freeing dynamically allocated memory

This approach makes the linked list reusable and type-independent.

Operations supported:
createList, insertEnd, displayList, searchElement, deleteElement, destroyList
*/

#ifndef SLIST_H
#define SLIST_H

#include<stdio.h>
#include<stdlib.h>

/* ADT:Generic Linked list
   ADT specification

   1.Objects:
     A singly linked list of generic elements (void*).

  2. Operations:
     createList, insertElement, deleteElement,
     retrieveElement, traverseList, destroyList

  3. Preconditions:
     List must be created before operations.

  4. Postconditions:
     Elements are inserted, deleted, searched correctly.

  5. Invariants:
     List structure remains valid
*/

typedef void (*PrintFunc)(void *); //Points to a function that takes generic data type and returns void which is used to display data type.
typedef int (*CompareFunc)(void * , void *); //Points to a function that takes two generic data types and returns int which is used to compare two data types. Used in search and delete operations.
typedef void (*FreeFunc) (void *);//Points to function that takes gdt and returns void which is used to free allocated memory to data type.


typedef struct sNode{
   void *data; //store any data type using void
   struct sNode *next; //pointer to next node
}sNode;

typedef sNode *slisttype; //list represented using head pointer

//ADT FUNCTION DECLARATIONS
/* 1. Create List 
   2. Insert Element
   3. Display List
   4. Search Element
   5. Delete Element
   6. Destroy List */
slisttype createList(); //creates an empty list
slisttype insertEnd(slisttype list, void *data); //inserts element at the end 
void displayList(slisttype list, PrintFunc print); //displays list elements
sNode* searchElement(slisttype list, void *key, CompareFunc compare); //searches an element in the list
slisttype deleteElement(slisttype list, void *key, CompareFunc compare, FreeFunc freeData); //delete element from the list
void destroyList(slisttype list, FreeFunc freeData);//destroys the list and frees memory

#endif