#include "search_sort.h"

// Array operations
void displayArray(int arr[], int n) {
    printf("Elements: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void sortArray(int arr[], int n) {
    // Bubble sort
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int sequentialSearch(int arr[], int n, int key, int* comparisons) {
    *comparisons = 0;
    for(int i = 0; i < n; i++) {
        (*comparisons)++;
        if(arr[i] == key) {
            return 1; // Found
        }
    }
    return 0; // Not found
}

int binarySearch(int arr[], int n, int key, int* comparisons) {
    *comparisons = 0;
    int low = 0, high = n - 1;
    while(low <= high) {
        (*comparisons)++;
        int mid = low + (high - low) / 2;
        if(arr[mid] == key) {
            return 1; // Found
        } else if(arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return 0; // Not found
}

// BST operations
Node* insertBST(Node* root, int data) {
    if(root == NULL) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->data = data;
        newNode->left = newNode->right = NULL;
        return newNode;
    }
    if(data < root->data) {
        root->left = insertBST(root->left, data);
    } else {
        root->right = insertBST(root->right, data);
    }
    return root;
}

int searchBST(Node* root, int key, int* comparisons) {
    *comparisons = 0;
    Node* current = root;
    while(current != NULL) {
        (*comparisons)++;
        if(current->data == key) {
            return 1; // Found
        } else if(key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return 0; // Not found
}

// AVL Tree operations
int getHeight(AVLNode* node) {
    if(node == NULL) return 0;
    return node->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* insertAVL(AVLNode* node, int data) {
    if(node == NULL) {
        AVLNode* newNode = (AVLNode*)malloc(sizeof(AVLNode));
        newNode->data = data;
        newNode->left = newNode->right = NULL;
        newNode->height = 1;
        return newNode;
    }

    if(data < node->data) {
        node->left = insertAVL(node->left, data);
    } else if(data > node->data) {
        node->right = insertAVL(node->right, data);
    } else {
        return node; // Duplicate, do nothing
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getHeight(node->left) - getHeight(node->right);

    // Left Left Case
    if(balance > 1 && data < node->left->data) {
        return rightRotate(node);
    }

    // Right Right Case
    if(balance < -1 && data > node->right->data) {
        return leftRotate(node);
    }

    // Left Right Case
    if(balance > 1 && data > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if(balance < -1 && data < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

int searchAVL(AVLNode* root, int key, int* comparisons) {
    *comparisons = 0;
    AVLNode* current = root;
    while(current != NULL) {
        (*comparisons)++;
        if(current->data == key) {
            return 1; // Found
        } else if(key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return 0; // Not found
}