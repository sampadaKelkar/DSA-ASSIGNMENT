/*
Author : Sampada Kelkar
Roll No:2540
Date : 11/3/26
----M-Way Search Tree----

Structure :
M-Way Search Tree is a multiway tree where each node can have up to M children.
Each node contains up to M-1 keys that separate the subtrees.
All keys in the left subtree are less than the key, and all in the right are greater.

Each node has :
1. numKeys -> number of keys in the node
2. keys -> array of keys (up to M-1)
3. children -> array of child pointers (up to M)
MWayTree is a type MWayTreeType which stores address of root node. If tree is empty == MWayTree is null.

------OPERATIONS---------

1. MWayTreeType createTree();
    Purpose: create a new empty tree
    Precondition: none
    Input: none
    Output: MWayTree (MWayTreeType)
    Postcondition : an empty tree is created (MWayTree = null)

2. void destroyTree(MWayTreeType tree);
    Purpose: delete all nodes from tree
    Precondition: tree should exist
    Input: tree of MWayTreeType
    Output: none
    Postcondition : all allocated memory is freed and tree becomes empty

3. MWayTreeType insertElement(MWayTreeType tree, treeElementType newElement);
    Purpose: Inserts a new element into tree
    Precondition: tree should exist
    Input: tree of MWayTreeType , and newElement (treeElementType)
    Output: tree of MWayTreeType
    Postcondition : new element is inserted

4. MWayTreeType deleteElement(MWayTreeType tree, treeElementType element);
    Purpose: delete a specified element from tree
    Precondition: tree should exist
    Input: tree of MWayTreeType , and element(treeElementType)
    Output: tree of MWayTreeType
    Postcondition : specified element is deleted

5. void traverseTree(MWayTreeType tree);
   Purpose : Traverse and display all elements of tree in order
   Precondition : tree should exist
   Input : tree(MWayTreeType)
   Output : None
   Postcondition : All elements are displayed in order

6. treeElementType retrieveElement(MWayTreeType tree, treeElementType element)
   Purpose : Search and retrieve a specific element
   Precondition : tree should exist
   Input : tree (MWayTreeType), element (treeElementType)
   Output : element (treeElementType)
   Postcondition : Element is returned if found, otherwise failure indication
*/

// Code

#ifndef MWAY_SEARCH_TREE_H
#define MWAY_SEARCH_TREE_H

#define M 4  // M-way, so max M children, M-1 keys

typedef int treeElementType;

typedef struct mwayNode {
    int numKeys;
    treeElementType keys[M-1];
    struct mwayNode *children[M];
} mwayNode;

typedef mwayNode* MWayTreeType;

MWayTreeType createTree();
void destroyTree(MWayTreeType tree);
MWayTreeType insertElement(MWayTreeType tree, treeElementType newElement);
MWayTreeType deleteElement(MWayTreeType tree, treeElementType element);
void traverseTree(MWayTreeType tree);
treeElementType retrieveElement(MWayTreeType tree, treeElementType element);

#endif