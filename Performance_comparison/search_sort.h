/*
    Author : Sapada Kelkar
    Date of creation : 04/02/2026

------------SEARCH APPLICATIONS HEADER FILE------------
    Header File: search_sort.h
    Purpose    : Contains function prototypes and data structure definitions
                 for searching and sorting applications.

Problem Statement:
Design a menu-driven program to perform searching operations using
different data structures. The program should first accept an integer and n number of elements from the user, followed by n integer elements and
store them in an array. The program should provide options to search for a given key
element using the following searching techniques:
--> Sequential Search on the entered array
--> Binary Search on the sorted array
--> Binary Search Tree (BST)
--> AVL Tree
For each searching technique, the program should display whether the element is found or not
and also display the number of comparisons performed during the search in tabular form for all results.
The program should continue to execute until the user chooses to exit.
The program should continue to execute until the user chooses to exit.
------------------------------------------------------------
START

    Display message "Enter the number of elements (n)"
    Accept n

    Display message "Enter n elements"
    Accept n elements and store them in array A

    Create Binary Search Tree BST using elements of A
    Create AVL Tree AVL using elements of A

    Repeat

        Display message "MENU"
        Display message "1. Display entered elements"
        Display message "2. Search using all methods"
        Display message "3. Exit"

        Display message "Enter your choice"
        Accept choice

        IF choice = 1 THEN
            Display elements of array A

        ELSE IF choice = 2 THEN
            Display message "Enter key to search"
            Accept key

            Perform Sequential Search on array A
            Perform Binary Search on sorted array A
            Perform search on Binary Search Tree (BST)
            Perform search on AVL Tree

            Display results in tabular form with Method, Found, Comparisons

        ELSE IF choice = 3 THEN
            Display message "Exiting program"

        ELSE
            Display message "Invalid choice"
        END IF

    Until choice = 3

*/

#ifndef SEARCH_SORT_H
#define SEARCH_SORT_H

#include <stdio.h>
#include <stdlib.h>

// Binary Search Tree Node
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// AVL Tree Node
typedef struct AVLNode {
    int data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

// Function prototypes for array operations
void displayArray(int arr[], int n);
void sortArray(int arr[], int n);
int sequentialSearch(int arr[], int n, int key, int* comparisons);
int binarySearch(int arr[], int n, int key, int* comparisons);

// Function prototypes for BST
Node* insertBST(Node* root, int data);
int searchBST(Node* root, int key, int* comparisons);

// Function prototypes for AVL Tree
AVLNode* insertAVL(AVLNode* node, int data);
int searchAVL(AVLNode* root, int key, int* comparisons);
int getHeight(AVLNode* node);
int max(int a, int b);
AVLNode* rightRotate(AVLNode* y);
AVLNode* leftRotate(AVLNode* x);

#endif // SEARCH_SORT_H