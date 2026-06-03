#ifndef SLIST_H
#define SLIST_H

#include <stdio.h>   // header file for standard input and output
#include <stdlib.h>  // header file for standard library functions like malloc and free


/*
Author : Sampada Kelkar
Date:05/01/2026

============================================================
            GENERIC SINGLY SORTED LINKED LIST
============================================================

INTRODUCTION:
This header file defines a generic singly sorted linked list.
The list can store different types of data such as:
1. Integer
2. Character
3. String

Generic behavior is achieved using:
- void pointers for data storage
- function pointers for comparison and printing

First the user will be given an option to choose the data type.
Then appropriate comparison and printing functions will be used and the respective operations will be performed.
The list maintains elements in sorted order using a
user-defined comparison function.

------------------------------------------------------------
DATA STRUCTURE->DETAILS:
Node Structure:
- data : pointer to void type data
- next : pointer to the next node

List Handle Structure:
- head  : pointer to the first node
- size  : size of each data element
- cmp   : pointer to comparison function
- print : pointer to printing function
============================================================
*/

/* comparing and printing function pointer typedefs */
typedef int (*cmp_func)(const void *a, const void *b);
typedef void (*print_func)(const void *print);

/* node structure */
typedef struct node
{
    void *data;
    struct node *next;
} node;

/*
list handle structure
*/
typedef struct slist
{
    node *head;
    size_t size;
    cmp_func cmp;
    print_func print;
} *slist;

/*
============================================================
                    ADT SPECIFICATIONS
============================================================

1. Create List
Purpose       : Creates an empty singly linked list
Precondition  : size > 0, cmp and print are valid
Input         : size  -> size of each data element
                cmp   -> pointer to comparison function
                print -> pointer to printing function
Output        : pointer to created list
Postcondition : returns a valid empty list

------------------------------------------------------------

2. Destroy List
Purpose       : Destroys the list and frees all allocated memory
Precondition  : slist is valid
Input         : slist -> pointer to singly linked list
Output        : slist
Postcondition : all memory is freed

------------------------------------------------------------

3. Insert Element
Purpose       : Inserts an element into the list in sorted order
Precondition  : slist and data are valid
Input         : slist -> pointer to singly linked list
                data  -> pointer to data element
Output        : slist
Postcondition : element is inserted maintaining sorted order

------------------------------------------------------------

4. Delete Element
Purpose       : Deletes an element from the list
Precondition  : slist and key are valid
Input         : slist -> pointer to singly linked list
                key   -> element to be deleted
Output        : slist
Postcondition : matching element is removed from the list

------------------------------------------------------------

5. Search Element
Purpose       : Searches for an element in the list
Precondition  : slist and key are valid
Input         : slist -> pointer to singly linked list
                key   -> element to search
Output        : pointer to found element or NULL
Postcondition : returns address of element if found

------------------------------------------------------------

6. Display List
Purpose       : Displays all elements of the list
Precondition  : slist is valid
Input         : slist -> pointer to singly linked list
Output        : void
Postcondition : all elements are displayed
============================================================
*/

/*
============================================================
                LIST OPERATIONS SUMMARY
============================================================
1. create_slist()   - Create an empty list
2. destroylist()   - Destroy the list
3. insert_element()- Insert element in sorted order
4. delete_element()- Delete an element
5. search_element()- Search an element
6. display_list()  - Display all elements
============================================================
*/

slist create_slist(size_t size, cmp_func cmp, print_func print);
slist destroylist(slist sl);
void insert_element(slist sl, const void *data);
void delete_element(slist sl, void *key);
void *search_element(slist sl, const void *key);
void display_list(slist sl);

#endif // SLIST_H
