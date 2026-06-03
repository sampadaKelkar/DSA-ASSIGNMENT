#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

// Helper function to get height of node
int getHeight(avlNode* node) {
    if (node == NULL) return 0;
    return node->height;
}

// Helper function to get maximum of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Helper function to create a new node
avlNode* createNode(treeElementType info) {
    avlNode* node = (avlNode*)malloc(sizeof(avlNode));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    node->info = info;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Helper function for right rotation
avlNode* rightRotate(avlNode* y) {
    avlNode* x = y->left;
    avlNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Helper function for left rotation
avlNode* leftRotate(avlNode* x) {
    avlNode* y = x->right;
    avlNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Helper function to get balance factor
int getBalance(avlNode* node) {
    if (node == NULL) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Helper function to find minimum value node
avlNode* minValueNode(avlNode* node) {
    avlNode* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

// Helper function to destroy tree recursively
void destroyTreeHelper(avlNode* node) {
    if (node != NULL) {
        destroyTreeHelper(node->left);
        destroyTreeHelper(node->right);
        free(node);
    }
}

// Helper function for inorder traversal
void inorderTraversal(avlNode* node) {
    if (node != NULL) {
        inorderTraversal(node->left);
        printf("%d ", node->info);
        inorderTraversal(node->right);
    }
}

// Helper function to search for an element
avlNode* search(avlNode* node, treeElementType element) {
    if (node == NULL || node->info == element)
        return node;

    if (element < node->info)
        return search(node->left, element);

    return search(node->right, element);
}

AVLTreeType createTree() {
    return NULL;
}

AVLTreeType destroyTree(AVLTreeType tree) {
    destroyTreeHelper(tree);
    return NULL;
}

AVLTreeType insertElement(AVLTreeType node, treeElementType info) {
    // Perform normal BST insertion
    if (node == NULL)
        return createNode(info);

    if (info < node->info)
        node->left = insertElement(node->left, info);
    else if (info > node->info)
        node->right = insertElement(node->right, info);
    else // Equal keys not allowed
        return node;

    // Update height of this ancestor node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // Get the balance factor
    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && info < node->left->info)
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && info > node->right->info)
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && info > node->left->info) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && info < node->right->info) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

AVLTreeType deleteElement(AVLTreeType root, treeElementType info) {
    // Perform standard BST delete
    if (root == NULL)
        return root;

    if (info < root->info)
        root->left = deleteElement(root->left, info);
    else if (info > root->info)
        root->right = deleteElement(root->right, info);
    else {
        // Node with only one child or no child
        if ((root->left == NULL) || (root->right == NULL)) {
            avlNode* temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else
                *root = *temp;

            free(temp);
        } else {
            // Node with two children: Get the inorder successor
            avlNode* temp = minValueNode(root->right);

            root->info = temp->info;

            root->right = deleteElement(root->right, temp->info);
        }
    }

    if (root == NULL)
        return root;

    // Update height
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    // Get balance factor
    int balance = getBalance(root);

    // Left Left Case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // Left Right Case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right Right Case
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // Right Left Case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void traverseTree(AVLTreeType tree) {
    inorderTraversal(tree);
}

treeElementType retrieveElement(AVLTreeType tree, treeElementType element) {
    avlNode* node = search(tree, element);
    if (node != NULL) {
        return node->info;
    } else {
        return -1; // Indicate not found
    }
}