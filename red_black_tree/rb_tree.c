#include <stdio.h>
#include <stdlib.h>
#include "rb_tree.h"

// Helper function to create a new node
rbNode* createNode(treeElementType info) {
    rbNode* newNode = (rbNode*)malloc(sizeof(rbNode));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    newNode->info = info;
    newNode->color = RED;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;
    return newNode;
}

// Helper function for left rotation
void leftRotate(RBTreeType* tree, rbNode* x) {
    rbNode* y = x->right;
    x->right = y->left;
    if (y->left != NULL) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == NULL) {
        *tree = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

// Helper function for right rotation
void rightRotate(RBTreeType* tree, rbNode* y) {
    rbNode* x = y->left;
    y->left = x->right;
    if (x->right != NULL) {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (y->parent == NULL) {
        *tree = x;
    } else if (y == y->parent->right) {
        y->parent->right = x;
    } else {
        y->parent->left = x;
    }
    x->right = y;
    y->parent = x;
}

// Helper function to fix violations after insertion
void fixInsert(RBTreeType* tree, rbNode* k) {
    rbNode* u;
    while (k->parent->color == RED) {
        if (k->parent == k->parent->parent->right) {
            u = k->parent->parent->left;
            if (u != NULL && u->color == RED) {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            } else {
                if (k == k->parent->left) {
                    k = k->parent;
                    rightRotate(tree, k);
                }
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                leftRotate(tree, k->parent->parent);
            }
        } else {
            u = k->parent->parent->right;
            if (u != NULL && u->color == RED) {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            } else {
                if (k == k->parent->right) {
                    k = k->parent;
                    leftRotate(tree, k);
                }
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                rightRotate(tree, k->parent->parent);
            }
        }
        if (k == *tree) {
            break;
        }
    }
    (*tree)->color = BLACK;
}

// Helper function to find minimum node
rbNode* minimum(rbNode* node) {
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

// Helper function to transplant nodes
void transplant(RBTreeType* tree, rbNode* u, rbNode* v) {
    if (u->parent == NULL) {
        *tree = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != NULL) {
        v->parent = u->parent;
    }
}

// Helper function to fix violations after deletion
void fixDelete(RBTreeType* tree, rbNode* x) {
    rbNode* s;
    while (x != *tree && x->color == BLACK) {
        if (x == x->parent->left) {
            s = x->parent->right;
            if (s->color == RED) {
                s->color = BLACK;
                x->parent->color = RED;
                leftRotate(tree, x->parent);
                s = x->parent->right;
            }
            if ((s->left == NULL || s->left->color == BLACK) &&
                (s->right == NULL || s->right->color == BLACK)) {
                s->color = RED;
                x = x->parent;
            } else {
                if (s->right == NULL || s->right->color == BLACK) {
                    if (s->left != NULL) {
                        s->left->color = BLACK;
                    }
                    s->color = RED;
                    rightRotate(tree, s);
                    s = x->parent->right;
                }
                s->color = x->parent->color;
                x->parent->color = BLACK;
                if (s->right != NULL) {
                    s->right->color = BLACK;
                }
                leftRotate(tree, x->parent);
                x = *tree;
            }
        } else {
            s = x->parent->left;
            if (s->color == RED) {
                s->color = BLACK;
                x->parent->color = RED;
                rightRotate(tree, x->parent);
                s = x->parent->left;
            }
            if ((s->right == NULL || s->right->color == BLACK) &&
                (s->left == NULL || s->left->color == BLACK)) {
                s->color = RED;
                x = x->parent;
            } else {
                if (s->left == NULL || s->left->color == BLACK) {
                    if (s->right != NULL) {
                        s->right->color = BLACK;
                    }
                    s->color = RED;
                    leftRotate(tree, s);
                    s = x->parent->left;
                }
                s->color = x->parent->color;
                x->parent->color = BLACK;
                if (s->left != NULL) {
                    s->left->color = BLACK;
                }
                rightRotate(tree, x->parent);
                x = *tree;
            }
        }
    }
    if (x != NULL) {
        x->color = BLACK;
    }
}

// Helper function to destroy tree recursively
void destroyTreeHelper(rbNode* node) {
    if (node != NULL) {
        destroyTreeHelper(node->left);
        destroyTreeHelper(node->right);
        free(node);
    }
}

// Helper function for inorder traversal
void inorderTraversal(rbNode* node) {
    if (node != NULL) {
        inorderTraversal(node->left);
        printf("%d ", node->info);
        inorderTraversal(node->right);
    }
}

// Helper function to search for an element
rbNode* search(RBTreeType tree, treeElementType element) {
    rbNode* current = tree;
    while (current != NULL) {
        if (element == current->info) {
            return current;
        } else if (element < current->info) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

RBTreeType createTree() {
    return NULL;
}

RBTreeType destroyTree(RBTreeType tree) {
    destroyTreeHelper(tree);
    return NULL;
}

RBTreeType insertElement(RBTreeType tree, treeElementType newElement) {
    rbNode* node = createNode(newElement);
    rbNode* y = NULL;
    rbNode* x = tree;

    while (x != NULL) {
        y = x;
        if (node->info < x->info) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    node->parent = y;
    if (y == NULL) {
        tree = node;
    } else if (node->info < y->info) {
        y->left = node;
    } else {
        y->right = node;
    }

    if (node->parent == NULL) {
        node->color = BLACK;
        return tree;
    }

    if (node->parent->parent == NULL) {
        return tree;
    }

    fixInsert(&tree, node);
    return tree;
}

RBTreeType deleteElement(RBTreeType tree, treeElementType element) {
    rbNode* z = search(tree, element);
    if (z == NULL) {
        printf("Element not found.\n");
        return tree;
    }

    rbNode* y = z;
    rbNode* x;
    Color y_original_color = y->color;

    if (z->left == NULL) {
        x = z->right;
        transplant(&tree, z, z->right);
    } else if (z->right == NULL) {
        x = z->left;
        transplant(&tree, z, z->left);
    } else {
        y = minimum(z->right);
        y_original_color = y->color;
        x = y->right;
        if (y->parent == z) {
            if (x != NULL) {
                x->parent = y;
            }
        } else {
            transplant(&tree, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(&tree, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (y_original_color == BLACK) {
        fixDelete(&tree, x);
    }

    return tree;
}

void traverseTree(RBTreeType tree) {
    inorderTraversal(tree);
}

treeElementType retrieveElement(RBTreeType tree, treeElementType element) {
    rbNode* node = search(tree, element);
    if (node != NULL) {
        return node->info;
    } else {
        return -1; // Indicate not found
    }
}