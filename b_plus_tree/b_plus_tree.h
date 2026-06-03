/*
Author : Sampada Kelkar
Roll No:2540
Date : 11/3/26
----B+ Tree----

Structure : 
B+ Tree is a self-balancing tree where all values are stored in leaves.
Internal nodes store keys for indexing and pointers to children.
Leaf nodes are linked for efficient range traversal.

Each node has :
1. isLeaf -> indicates if this node is a leaf
2. numKeys -> number of keys currently stored
3. keys -> array of keys
4. children -> pointers to child nodes (internal nodes)
5. next -> pointer to next leaf node (for leaf nodes)
BPlusTree is a type BPlusTreeType which stores address of root node. If tree is empty == BPlusTree is null.
Tree maintains balance with B+ tree properties.

------OPERATIONS---------

1. BPlusTreeType createTree();
    Purpose: create a new empty tree
    Precondition: none
    Input: none
    Output: BPlusTree (BPlusTreeType)
    Postcondition : an empty tree is created (BPlusTree = null)

2. void destroyTree(BPlusTreeType tree);
    Purpose: delete all nodes from tree
    Precondition: tree should exist
    Input: tree of BPlusTreeType
    Output: none
    Postcondition : all allocated memory is freed and tree becomes empty

3. BPlusTreeType insertElement(BPlusTreeType tree, treeElementType newElement);
    Purpose: Inserts a new element into tree maintaining balance
    Precondition: tree should exist
    Input: tree of BPlusTreeType , and newElement (treeElementType) 
    Output: tree of BPlusTreeType
    Postcondition : new element is inserted and tree is balanced

4. BPlusTreeType deleteElement(BPlusTreeType tree, treeElementType element);
    Purpose: delete a specified element from tree maintaining balance
    Precondition: tree should exist
    Input: tree of BPlusTreeType , and element(treeElementType) 
    Output: tree of BPlusTreeType
    Postcondition : specified element is deleted and tree is balanced

5. void traverseTree(BPlusTreeType tree);
   Purpose : Traverse and display all elements of tree in order
   Precondition : tree should exist
   Input : tree(BPlusTreeType)
   Output : None
   Postcondition : All elements are displayed in order

6. treeElementType retrieveElement(BPlusTreeType tree, treeElementType element)
   Purpose : Search and retrieve a specific element
   Precondition : tree should exist
   Input : tree (BPlusTreeType), element (treeElementType)
   Output : element (treeElementType)
   Postcondition : Element is returned if found, otherwise failure indication
*/

#ifndef B_PLUS_TREE_H
#define B_PLUS_TREE_H

typedef int treeElementType;

#define ORDER 3  // Minimum degree (t); can be adjusted

typedef struct bPlusNode {
    int isLeaf;
    int numKeys;
    treeElementType keys[2 * ORDER];
    struct bPlusNode *children[2 * ORDER + 1];
    struct bPlusNode *next;
} bPlusNode;

typedef bPlusNode* BPlusTreeType;

BPlusTreeType createTree();
void destroyTree(BPlusTreeType tree);
BPlusTreeType insertElement(BPlusTreeType tree, treeElementType newElement);
BPlusTreeType deleteElement(BPlusTreeType tree, treeElementType element);
void traverseTree(BPlusTreeType tree);
treeElementType retrieveElement(BPlusTreeType tree, treeElementType element);

#endif