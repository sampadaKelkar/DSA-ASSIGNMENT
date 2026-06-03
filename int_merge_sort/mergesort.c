#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mergesort.h"

/* ==================================================
Function : merge
Purpose        : Merges two sorted subarrays
Preconditions  : Subarrays must be sorted
Input          : void *arr, left, mid, right,
                 element size, comparison function
Output         : Merged sorted array
Postconditions : Elements are merged in order
================================================== */
void merge(void *arr, int left, int mid, int right, size_t size,
           int (*cmp)(const void *, const void *))
{
    int i, j, k;
    int n = mid - left + 1;   // size of left subarray
    int m = right - mid;     // size of right subarray

    char *a = (char *)arr;

    char *L = (char *)malloc(n * size);
    char *R = (char *)malloc(m * size);

    /* Copy data to temporary arrays */
    for (i = 0; i < n; i++)
        memcpy(L + i * size, a + (left + i) * size, size);

    for (j = 0; j < m; j++)
        memcpy(R + j * size, a + (mid + 1 + j) * size, size);

    i = 0;
    j = 0;
    k = left;

    /* Merge the temp arrays */
    while (i < n && j < m)
    {
        if (cmp(L + i * size, R + j * size) <= 0)
            memcpy(a + k++ * size, L + i++ * size, size);
        else
            memcpy(a + k++ * size, R + j++ * size, size);
    }

    /* Copy remaining elements */
    while (i < n)
        memcpy(a + k++ * size, L + i++ * size, size);

    while (j < m)
        memcpy(a + k++ * size, R + j++ * size, size);

    free(L);
    free(R);
}

/* ==================================================
Function : mergeSort
Purpose        : Sorts an array using merge sort
Preconditions  : Array must be initialized
Input          : void *arr, left index, right index,
                 element size, comparison function
Output         : Sorted array
Postconditions : Array elements are sorted
================================================== */
void mergeSort(void *arr, int left, int right, size_t size,
               int (*cmp)(const void *, const void *))
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid, size, cmp);      // sort first half
        mergeSort(arr, mid + 1, right, size, cmp); // sort second half
        merge(arr, left, mid, right, size, cmp);   // merge halves
    }
}

/* ==================================================
Function : compareInt
Purpose        : Compares two integers
Preconditions  : a and b point to valid integers
Input          : Two integer pointers
Output         : -1 if a < b, 0 if a == b, 1 if a > b
Postconditions : Comparison result returned
================================================== */
int compareInt(const void *a, const void *b)
{
    int val1 = *(int *)a;
    int val2 = *(int *)b;

    if (val1 < val2)
        return -1;
    else if (val1 > val2)
        return 1;
    else
        return 0;
}

/* ==================================================
Function : compareChar
Purpose        : Compares two characters
Preconditions  : a and b point to valid characters
Input          : Two character pointers
Output         : -1 if a < b, 0 if a == b, 1 if a > b
Postconditions : Comparison result returned
================================================== */
int compareChar(const void *a, const void *b)
{
    char val1 = *(char *)a;
    char val2 = *(char *)b;

    if (val1 < val2)
        return -1;
    else if (val1 > val2)
        return 1;
    else
        return 0;
}

/* ==================================================
Function : compareString
Purpose        : Compares two strings
Preconditions  : a and b point to valid strings
Input          : Two string pointers
Output         : Result from strcmp
Postconditions : Comparison result returned
================================================== */
int compareString(const void *a, const void *b)
{
    return strcmp(*(char **)a, *(char **)b);
}

/* ==================================================
Function : displayArray
Purpose        : Displays elements of array
Preconditions  : arr is initialized, n > 0
Input          : void *arr, int n (number of elements),
                 int type (1=int, 2=char, 3=string)
Output         : Array elements printed to console
Postconditions : Elements displayed
================================================== */
void displayArray(void *arr, int n, int type)
{
    if (type == 1)
    {
        /* Integer array */
        int *a = (int *)arr;
        for (int i = 0; i < n; i++)
            printf("%d ", a[i]);
    }
    else if (type == 2)
    {
        /* Character array */
        char *a = (char *)arr;
        for (int i = 0; i < n; i++)
            printf("%c ", a[i]);
    }
    else if (type == 3)
    {
        /* String array */
        char **a = (char **)arr;
        for (int i = 0; i < n; i++)
            printf("%s ", a[i]);
    }
    printf("\n");
}
