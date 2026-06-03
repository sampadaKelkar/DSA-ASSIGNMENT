#include <stdio.h>
#include <stdlib.h>
#include "rb_tree.h"

int main() {
    RBTreeType tree = createTree();
    int choice, element;

    while (1) {
        printf("\nRed-Black Tree Operations:\n");
        printf("1. Insert Element\n");
        printf("2. Delete Element\n");
        printf("3. Traverse Tree\n");
        printf("4. Retrieve Element\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter element to insert: ");
                scanf("%d", &element);
                tree = insertElement(tree, element);
                printf("Element inserted.\n");
                break;
            case 2:
                printf("Enter element to delete: ");
                scanf("%d", &element);
                tree = deleteElement(tree, element);
                printf("Element deleted.\n");
                break;
            case 3:
                printf("Tree elements (inorder): ");
                traverseTree(tree);
                printf("\n");
                break;
            case 4:
                printf("Enter element to retrieve: ");
                scanf("%d", &element);
                int retrieved = retrieveElement(tree, element);
                if (retrieved != -1) {
                    printf("Element found: %d\n", retrieved);
                } else {
                    printf("Element not found.\n");
                }
                break;
            case 5:
                tree = destroyTree(tree);
                printf("Tree destroyed. Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}