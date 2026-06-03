#include <stdio.h>
#include <stdlib.h>
#include "mway_search_tree.h"

// Helper function to create a new node
mwayNode* createNode() {
    mwayNode* node = (mwayNode*)malloc(sizeof(mwayNode));
    node->numKeys = 0;
    for (int i = 0; i < M; i++) {
        node->children[i] = NULL;
    }
    return node;
}

// Create an empty tree
MWayTreeType createTree() {
    return NULL;
}

// Helper function to destroy a subtree
void destroySubtree(mwayNode* node) {
    if (node == NULL) return;
    
    for (int i = 0; i <= node->numKeys; i++) {
        destroySubtree(node->children[i]);
    }
    free(node);
}

// Destroy the entire tree
void destroyTree(MWayTreeType tree) {
    destroySubtree(tree);
}

// Helper function to find if node is leaf
int isLeaf(mwayNode* node) {
    return node->children[0] == NULL;
}

// Insert an element
MWayTreeType insertElement(MWayTreeType tree, treeElementType newElement) {
    if (tree == NULL) {
        // Create root
        tree = createNode();
        tree->keys[tree->numKeys++] = newElement;
        return tree;
    }
    
    // Find the leaf to insert into
    mwayNode* current = tree;
    while (!isLeaf(current)) {
        int i = 0;
        while (i < current->numKeys && newElement >= current->keys[i]) i++;
        current = current->children[i];
    }
    
    // Insert into leaf
    int i = 0;
    while (i < current->numKeys && newElement > current->keys[i]) i++;
    
    // Shift keys to make space
    for (int j = current->numKeys; j > i; j--) {
        current->keys[j] = current->keys[j - 1];
    }
    current->keys[i] = newElement;
    current->numKeys++;
    
    // If leaf is full, split (simplified)
    if (current->numKeys == M - 1) {
        // Simplified split
        mwayNode* newNode = createNode();
        int mid = current->numKeys / 2;
        
        for (int j = mid; j < current->numKeys; j++) {
            newNode->keys[newNode->numKeys++] = current->keys[j];
        }
        current->numKeys = mid;
        
        // If root split, create new root
        if (current == tree) {
            mwayNode* newRoot = createNode();
            newRoot->keys[0] = newNode->keys[0];
            newRoot->numKeys = 1;
            newRoot->children[0] = current;
            newRoot->children[1] = newNode;
            tree = newRoot;
        }
    }
    
    return tree;
}

// Delete an element (simplified)
MWayTreeType deleteElement(MWayTreeType tree, treeElementType element) {
    if (tree == NULL) return NULL;
    
    // Find the leaf containing the element
    mwayNode* current = tree;
    while (!isLeaf(current)) {
        int i = 0;
        while (i < current->numKeys && element > current->keys[i]) i++;
        current = current->children[i];
    }
    
    // Find and remove the element
    int i = 0;
    while (i < current->numKeys && current->keys[i] != element) i++;
    
    if (i < current->numKeys) {
        // Shift keys to fill the gap
        for (int j = i; j < current->numKeys - 1; j++) {
            current->keys[j] = current->keys[j + 1];
        }
        current->numKeys--;
    }
    
    return tree;
}

// Helper function to traverse leaves
void traverseLeaves(mwayNode* node) {
    if (node == NULL) return;
    
    if (isLeaf(node)) {
        for (int i = 0; i < node->numKeys; i++) {
            printf("%d ", node->keys[i]);
        }
    } else {
        for (int i = 0; i <= node->numKeys; i++) {
            traverseLeaves(node->children[i]);
        }
    }
}

// Traverse the tree (print leaves in order)
void traverseTree(MWayTreeType tree) {
    if (tree == NULL) {
        printf("Tree is empty\n");
        return;
    }
    
    traverseLeaves(tree);
    printf("\n");
}

// Retrieve an element
treeElementType retrieveElement(MWayTreeType tree, treeElementType element) {
    if (tree == NULL) return -1; // Assuming -1 indicates not found
    
    // Find the leaf that should contain the element
    mwayNode* current = tree;
    while (!isLeaf(current)) {
        int i = 0;
        while (i < current->numKeys && element >= current->keys[i]) i++;
        current = current->children[i];
    }
    
    // Search in the leaf
    for (int i = 0; i < current->numKeys; i++) {
        if (current->keys[i] == element) {
            return current->keys[i];
        }
    }
    
    return -1; // Not found
}