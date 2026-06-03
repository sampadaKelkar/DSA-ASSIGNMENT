#include <stdio.h>
#include <stdlib.h>
#include "b_plus_tree.h"

static bPlusNode* createNode(int isLeaf) {
    bPlusNode* node = (bPlusNode*)malloc(sizeof(bPlusNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->isLeaf = isLeaf;
    node->numKeys = 0;
    node->next = NULL;
    for (int i = 0; i < 2 * ORDER + 1; i++) {
        node->children[i] = NULL;
    }
    return node;
}

BPlusTreeType createTree() {
    return NULL;
}

static void destroySubtree(bPlusNode* node) {
    if (node == NULL) return;
    if (!node->isLeaf) {
        for (int i = 0; i <= node->numKeys; i++) {
            destroySubtree(node->children[i]);
        }
    }
    free(node);
}

void destroyTree(BPlusTreeType tree) {
    destroySubtree(tree);
}

static bPlusNode* splitLeaf(bPlusNode* leaf) {
    int mid = (2 * ORDER + 1) / 2;
    bPlusNode* newLeaf = createNode(1);

    for (int i = mid; i < leaf->numKeys; i++) {
        newLeaf->keys[newLeaf->numKeys++] = leaf->keys[i];
    }
    leaf->numKeys = mid;

    newLeaf->next = leaf->next;
    leaf->next = newLeaf;

    return newLeaf;
}

static bPlusNode* insertIntoParent(bPlusNode* root, bPlusNode* left, treeElementType key, bPlusNode* right) {
    if (root == NULL) {
        // Create new root
        bPlusNode* newRoot = createNode(0);
        newRoot->keys[0] = key;
        newRoot->numKeys = 1;
        newRoot->children[0] = left;
        newRoot->children[1] = right;
        return newRoot;
    }

    // Find child index for insertion
    int idx = 0;
    while (idx < root->numKeys && root->children[idx] != left) idx++;
    if (idx > root->numKeys) idx = root->numKeys;

    for (int i = root->numKeys; i > idx; i--) {
        root->keys[i] = root->keys[i - 1];
        root->children[i + 1] = root->children[i];
    }

    root->keys[idx] = key;
    root->children[idx + 1] = right;
    root->numKeys++;

    if (root->numKeys == 2 * ORDER) {
        // Split internal node
        int mid = ORDER;
        bPlusNode* newInternal = createNode(0);
        for (int i = mid + 1; i < root->numKeys; i++) {
            newInternal->keys[newInternal->numKeys++] = root->keys[i];
            newInternal->children[newInternal->numKeys] = root->children[i + 1];
        }
        treeElementType upKey = root->keys[mid];
        root->numKeys = mid;
        return insertIntoParent(NULL, root, upKey, newInternal);
    }

    return root;
}

BPlusTreeType insertElement(BPlusTreeType tree, treeElementType newElement) {
    if (tree == NULL) {
        tree = createNode(1);
        tree->keys[tree->numKeys++] = newElement;
        return tree;
    }

    // Find leaf
    bPlusNode* node = tree;
    while (!node->isLeaf) {
        int i = 0;
        while (i < node->numKeys && newElement >= node->keys[i]) i++;
        node = node->children[i];
    }

    // Insert into leaf
    int i = node->numKeys - 1;
    while (i >= 0 && node->keys[i] > newElement) {
        node->keys[i + 1] = node->keys[i];
        i--;
    }
    node->keys[i + 1] = newElement;
    node->numKeys++;

    if (node->numKeys == 2 * ORDER) {
        bPlusNode* newLeaf = splitLeaf(node);
        tree = insertIntoParent(tree, node, newLeaf->keys[0], newLeaf);
    }

    return tree;
}

BPlusTreeType deleteElement(BPlusTreeType tree, treeElementType element) {
    if (tree == NULL) return NULL;

    // Find leaf
    bPlusNode* node = tree;
    while (!node->isLeaf) {
        int i = 0;
        while (i < node->numKeys && element >= node->keys[i]) i++;
        node = node->children[i];
    }

    int idx = 0;
    while (idx < node->numKeys && node->keys[idx] != element) idx++;
    if (idx == node->numKeys) return tree; // not found

    for (int i = idx; i < node->numKeys - 1; i++) {
        node->keys[i] = node->keys[i + 1];
    }
    node->numKeys--;

    return tree;
}

void traverseTree(BPlusTreeType tree) {
    if (tree == NULL) {
        printf("Tree is empty\n");
        return;
    }

    bPlusNode* node = tree;
    while (!node->isLeaf) node = node->children[0];

    while (node != NULL) {
        for (int i = 0; i < node->numKeys; i++) {
            printf("%d ", node->keys[i]);
        }
        node = node->next;
    }
    printf("\n");
}

treeElementType retrieveElement(BPlusTreeType tree, treeElementType element) {
    if (tree == NULL) return -1;

    bPlusNode* node = tree;
    while (!node->isLeaf) {
        int i = 0;
        while (i < node->numKeys && element >= node->keys[i]) i++;
        node = node->children[i];
    }

    for (int i = 0; i < node->numKeys; i++) {
        if (node->keys[i] == element) return node->keys[i];
    }

    return -1;
}
