#include "search_sort.h"

int main() {
    int n, choice, key, comparisons;
    printf("Enter the number of elements (n): ");
    scanf("%d", &n);

    int arr[n];
    int sortedArr[n];
    printf("Enter %d elements: ", n);
    for(int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        sortedArr[i] = arr[i];
    }

    // Create BST
    Node* bst = NULL;
    for(int i = 0; i < n; i++) {
        bst = insertBST(bst, arr[i]);
    }

    // Create AVL Tree
    AVLNode* avl = NULL;
    for(int i = 0; i < n; i++) {
        avl = insertAVL(avl, arr[i]);
    }

    do {
        printf("\nMENU\n");
        printf("1. Display entered elements\n");
        printf("2. Search using all methods\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displayArray(arr, n);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                // Perform all searches
                int comp_seq, comp_bin, comp_bst, comp_avl;
                int found_seq = sequentialSearch(arr, n, key, &comp_seq);
                sortArray(sortedArr, n); // sort for binary search
                int found_bin = binarySearch(sortedArr, n, key, &comp_bin);
                int found_bst = searchBST(bst, key, &comp_bst);
                int found_avl = searchAVL(avl, key, &comp_avl);
                // Print table
                printf("+---------------------+----------------+-------------+\n");
                printf("| Search Method       | Found          | Comparisons |\n");
                printf("+---------------------+----------------+-------------+\n");
                printf("| %-19s | %-14s | %-11d |\n", "Sequential Search", found_seq ? "Yes" : "No", comp_seq);
                printf("| %-19s | %-14s | %-11d |\n", "Binary Search", found_bin ? "Yes" : "No", comp_bin);
                printf("| %-19s | %-14s | %-11d |\n", "Binary Search Tree", found_bst ? "Yes" : "No", comp_bst);
                printf("| %-19s | %-14s | %-11d |\n", "AVL Tree", found_avl ? "Yes" : "No", comp_avl);
                printf("+---------------------+----------------+-------------+\n");
                break;
            case 3:
                printf("Exiting program\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while(choice != 3);

    return 0;
}