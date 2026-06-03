#include <stdio.h>
#include "synthetic.h"

int main() {
    sListType list = createList();
    int choice, N, lb, ub, element, result;

    do {
        printf("\n--- Synthetic Data Generator ---\n");
        printf("1. Generate Synthetic Data\n");
        printf("2. Display List\n");
        printf("3. Search Element\n");
        printf("4. Destroy List\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter N (count): ");
                scanf("%d", &N);
                printf("Enter lower bound: ");
                scanf("%d", &lb);
                printf("Enter upper bound: ");
                scanf("%d", &ub);

                if (lb > ub) {
                    printf("Invalid range!\n");
                } else {
                    list = generateSynthetic(list, N, lb, ub);
                    printf("Data generated successfully!\n");
                }
                break;

            case 2:
                traverseList(list);
                break;

            case 3:
                printf("Enter element to search: ");
                scanf("%d", &element);
                result = retrieveElement(list, element);

                if (result == -1)
                    printf("Element not found\n");
                else
                    printf("Element found: %d\n", result);
                break;

            case 4:
                list = destroyList(list);
                printf("List destroyed\n");
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 5);

    return 0;
}