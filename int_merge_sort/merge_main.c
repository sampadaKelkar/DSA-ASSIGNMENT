#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mergesort.h"

int main()
{
    int choice, n, type;

    while (1)
    {
        printf("\n===== Generic Merge Sort Menu =====\n");
        printf("1. Sort Integer Array\n");
        printf("2. Sort Character Array\n");
        printf("3. Sort String Array\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 4)
        {
            printf("Exiting...\n");
            break;
        }

        printf("Enter number of elements: ");
        scanf("%d", &n);

        if (choice == 1)
        {
            /* Integer array */
            int *arr = (int *)malloc(n * sizeof(int));
            printf("Enter %d integers:\n", n);
            for (int i = 0; i < n; i++)
                scanf("%d", &arr[i]);

            mergeSort(arr, 0, n - 1, sizeof(int), compareInt);

            printf("Sorted Array:\n");
            displayArray(arr, n, 1);
            free(arr);
        }
        else if (choice == 2)
        {
            /* Character array */
            char *arr = (char *)malloc(n * sizeof(char));
            printf("Enter %d characters:\n", n);
            for (int i = 0; i < n; i++)
                scanf(" %c", &arr[i]);

            mergeSort(arr, 0, n - 1, sizeof(char), compareChar);

            printf("Sorted Array:\n");
            displayArray(arr, n, 2);
            free(arr);
        }
        else if (choice == 3)
        {
            /* String array */
            char **arr = (char **)malloc(n * sizeof(char *));
            printf("Enter %d strings:\n", n);

            for (int i = 0; i < n; i++)
            {
                arr[i] = (char *)malloc(50 * sizeof(char));
                scanf("%s", arr[i]);
            }

            mergeSort(arr, 0, n - 1, sizeof(char *), compareString);

            printf("Sorted Array:\n");
            displayArray(arr, n, 3);

            for (int i = 0; i < n; i++)
                free(arr[i]);
            free(arr);
        }
        else
        {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
