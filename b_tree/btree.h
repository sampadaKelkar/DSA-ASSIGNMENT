#ifndef BTREE_H
#define BTREE_H

#include <stdio.h>   // header file for standard input and output
#include <stdlib.h>  // header file for standard library functions like malloc and free
#include <string.h>  // header file for memory operations


/*
Author : Sampada Kelkar
Roll No:2540
Date : 2/3/25

============================================================
               GENERIC B-TREE (ORDER t)
============================================================

INTRODUCTION:
This header file defines a generic B-Tree of minimum degree t.
The tree can store different types of data such as:
1. Integer
2. Character
3. String

Generic behavior is achieved using:
- void pointers for data storage
- function pointers for comparison and printing

First the user will be given an option to choose the data type.
Then appropriate comparison and printing functions will be used
and the respective operations will be performed.

The B-Tree maintains elements in sorted order and guarantees
O(log n) time for search, insert, and delete operations.

------------------------------------------------------------
DATA STRUCTURE -> DETAILS:

B-Tree Properties (minimum degree t):
- Every node has at most  2t - 1  keys
- Every non-root node has at least  t - 1  keys
- Every non-leaf node has exactly  (number of keys + 1)  children
- All leaves appear at the same depth
- Keys within a node are stored in sorted order

Node Structure:
- keys     : array of void* pointers to keys  (max 2t-1)
- children : array of child node pointers     (max 2t)
- n        : current number of keys in node
- leaf     : flag indicating whether node is a leaf

Tree Handle Structure:
- root     : pointer to the root node
- t        : minimum degree of the B-Tree
- key_size : size of each key element
- cmp      : pointer to comparison function
- print    : pointer to printing function
============================================================
*/

/* comparing and printing function pointer typedefs */
typedef int  (*btree_cmp_func)  (const void *a, const void *b);
typedef void (*btree_print_func)(const void *data);

/* B-Tree node structure */
typedef struct btree_node
{
    void              **keys;       /* array of key pointers  (max 2t-1) */
    struct btree_node **children;   /* array of child pointers (max 2t)  */
    int                 n;          /* current number of keys             */
    int                 leaf;       /* 1 if leaf node, 0 otherwise        */
} btree_node;

/*
B-Tree handle structure
*/
typedef struct btree
{
    btree_node      *root;
    int              t;          /* minimum degree (t >= 2)             */
    size_t           key_size;   /* size of each key element in bytes   */
    btree_cmp_func   cmp;        /* pointer to comparison function      */
    btree_print_func print;      /* pointer to printing function        */
} *btree;

/*
============================================================
                    ADT SPECIFICATIONS
============================================================

1. Create B-Tree
Purpose       : Creates an empty B-Tree of minimum degree t
Precondition  : t >= 2, key_size > 0, cmp and print are valid
Input         : t        -> minimum degree of the B-Tree
                key_size -> size of each key element
                cmp      -> pointer to comparison function
                print    -> pointer to printing function
Output        : pointer to created B-Tree
Postcondition : returns a valid empty B-Tree with a single
                empty leaf as root

------------------------------------------------------------

2. Destroy B-Tree
Purpose       : Destroys the B-Tree and frees all allocated memory
Precondition  : bt is a valid B-Tree pointer
Input         : bt -> pointer to B-Tree handle
Output        : NULL
Postcondition : all nodes and key copies are freed;
                the handle itself is freed

------------------------------------------------------------

3. Insert Key
Purpose       : Inserts a key into the B-Tree maintaining
                sorted order and B-Tree balance properties
Precondition  : bt and key are valid; no duplicate keys
Input         : bt  -> pointer to B-Tree handle
                key -> pointer to key to insert
Output        : void
Postcondition : key is inserted; root is split if full;
                all B-Tree invariants are preserved

------------------------------------------------------------

4. Delete Key
Purpose       : Deletes a key from the B-Tree
Precondition  : bt and key are valid
Input         : bt  -> pointer to B-Tree handle
                key -> pointer to key to delete
Output        : void
Postcondition : matching key is removed; nodes are merged or
                keys borrowed as needed; B-Tree invariants
                are preserved

------------------------------------------------------------

5. Search Key
Purpose       : Searches for a key in the B-Tree
Precondition  : bt and key are valid
Input         : bt  -> pointer to B-Tree handle
                key -> pointer to key to search
Output        : pointer to found key or NULL
Postcondition : returns address of key data if found,
                NULL otherwise; tree is not modified

------------------------------------------------------------

6. Display B-Tree
Purpose       : Displays all keys of the B-Tree level by level
Precondition  : bt is a valid B-Tree pointer
Input         : bt -> pointer to B-Tree handle
Output        : void
Postcondition : all keys are printed level-order (BFS);
                tree structure is not modified

------------------------------------------------------------

7. Get Height
Purpose       : Returns the height of the B-Tree
Precondition  : bt is a valid B-Tree pointer
Input         : bt -> pointer to B-Tree handle
Output        : integer height (0 if tree is empty)
Postcondition : returns height; tree is not modified

------------------------------------------------------------

8. Get Count
Purpose       : Returns the total number of keys in the B-Tree
Precondition  : bt is a valid B-Tree pointer
Input         : bt -> pointer to B-Tree handle
Output        : integer count
Postcondition : returns total key count; tree is not modified

============================================================
*/

/*
============================================================
                BTREE OPERATIONS SUMMARY
============================================================
1. create_btree()   - Create an empty B-Tree of degree t
2. destroy_btree()  - Destroy the B-Tree and free all memory
3. insert_key()     - Insert a key maintaining B-Tree balance
4. delete_key()     - Delete a key and rebalance if needed
5. search_key()     - Search for a key, return pointer or NULL
6. display_btree()  - Display all keys level by level
7. btree_height()   - Return the height of the B-Tree
8. btree_count()    - Return total number of keys
============================================================
*/

btree  create_btree  (int t, size_t key_size,
                      btree_cmp_func cmp, btree_print_func print);
btree  destroy_btree (btree bt);
void   insert_key    (btree bt, const void *key);
void   delete_key    (btree bt, const void *key);
void  *search_key    (btree bt, const void *key);
void   display_btree (btree bt);
int    btree_height  (btree bt);
int    btree_count   (btree bt);

#endif // BTREE_H