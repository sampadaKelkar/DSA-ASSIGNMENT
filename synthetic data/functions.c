#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "synthetic.h"

// Create empty list
sListType createList() {
    return NULL;
}

// Destroy list
sListType destroyList(sListType sList) {
    nodeType *temp;
    while (sList != NULL) {
        temp = sList;
        sList = sList->next;
        free(temp);
    }
    return NULL;
}

// Insert in sorted order
sListType insertElement(sListType sList, listElementType newElement) {
    nodeType *newNode = (nodeType*)malloc(sizeof(nodeType));
    newNode->info = newElement;
    newNode->next = NULL;

    if (sList == NULL || newElement < sList->info) {
        newNode->next = sList;
        return newNode;
    }

    nodeType *current = sList;
    while (current->next != NULL && current->next->info < newElement) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;

    return sList;
}

// Traverse list
void traverseList(sListType sList) {
    if (sList == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("List elements: ");
    while (sList != NULL) {
        printf("%d ", sList->info);
        sList = sList->next;
    }
    printf("\n");
}

// Retrieve element
listElementType retrieveElement(sListType sList, listElementType element) {
    while (sList != NULL) {
        if (sList->info == element)
            return element;
        sList = sList->next;
    }
    return -1;
}

// Generate synthetic data
sListType generateSynthetic(sListType sList, int N, int lb, int ub) {
    int i, num;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        num = lb + rand() % (ub - lb + 1);
        sList = insertElement(sList, num);
    }

    return sList;
}