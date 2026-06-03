#include <stdio.h>
#include "b_plus_tree.h"

int main(void) {
    BPlusTreeType tree = createTree();
    int choice;
    treeElementType value;

    do {
        printf("\n=== B+ Tree Menu ===\n");
        printf("1. Insert element\n");
        printf("2. Delete element\n");
        printf("3. Search element\n");
        printf("4. Traverse tree (in order)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            // Clear invalid input
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = 0;
        }

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                if (scanf("%d", &value) == 1) {
                    tree = insertElement(tree, value);
                    printf("Inserted %d\n", value);
                }
                break;
            case 2:
                printf("Enter value to delete: ");
                if (scanf("%d", &value) == 1) {
                    tree = deleteElement(tree, value);
                    printf("Deleted %d (if present)\n", value);
                }
                break;
            case 3:
                printf("Enter value to search: ");
                if (scanf("%d", &value) == 1) {
                    treeElementType found = retrieveElement(tree, value);
                    if (found != -1) {
                        printf("Element %d found\n", found);
                    } else {
                        printf("Element %d not found\n", value);
                    }
                }
                break;
            case 4:
                printf("Tree (in order): ");
                traverseTree(tree);
                break;
            case 5:
                destroyTree(tree);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}
