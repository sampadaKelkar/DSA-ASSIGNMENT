/*
Author : Sampada Kelkar
Date : 19/01/2026
==================================================
Generic Merge Sort : Header File

Merge Sort is a divide and conquer algorithm that
divides the array into halves, recursively sorts
them and then merges the sorted halves.

Supported Data Types:
1. Integer
2. Character
3. String
==================================================
*/

/* ==================================================
ADT : Generic Merge Sort
--------------------------------------------------
Data Objects:
A finite collection of elements of type
int / char / string stored in an array.

Operations:
mergeSort, merge, compareInt, compareChar,
compareString, displayArray, menu
================================================== */

/* ==================================================
Function : mergeSort
Purpose        : Sorts an array using merge sort
Preconditions  : Array must be initialized
Input          : void *arr, int left, int right,
                 size_t size, comparison function
Output         : Sorted array
Postconditions : Array elements are sorted
================================================== */

/* ==================================================
Function : merge
Purpose        : Merges two sorted subarrays
Preconditions  : Subarrays must be sorted
Input          : void *arr, left, mid, right
Output         : Merged sorted array
Postconditions : Elements are merged in order
================================================== */

/* ==================================================
Function : compareInt
Purpose        : Compares two integers
================================================== */

/* ==================================================
Function : compareChar
Purpose        : Compares two characters
================================================== */

/* ==================================================
Function : compareString
Purpose        : Compares two strings
================================================== */

/* ==================================================
Function : displayArray
Purpose        : Displays elements of array
================================================== */

/* ==================================================
Function : menu
Purpose        : Displays menu options
================================================== */

#ifndef MERGESORT_H
#define MERGESORT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- Function Prototypes ---------- */

/* Merge sort core */
void mergeSort(void *arr, int left, int right, size_t size,
               int (*cmp)(const void *, const void *));

void merge(void *arr, int left, int mid, int right, size_t size,
           int (*cmp)(const void *, const void *));

/* Comparison functions */
int compareInt(const void *a, const void *b);
int compareChar(const void *a, const void *b);
int compareString(const void *a, const void *b);

/* Utility functions */
void displayArray(void *arr, int n, int type);
void menu();

#endif // MERGESORT_H
