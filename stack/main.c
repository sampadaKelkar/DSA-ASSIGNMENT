#include <stdio.h>
#include "stack_functions.h"

int main() {
    int choice, element;
    stackType stack = CreateStack(10);  // Stack of size 10

    do {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek (Top Element)\n");
        printf("4. Check if Empty\n");
        printf("5. Check if Full\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter element to push: ");
                scanf("%d", &element);
                pushElement(&stack, element);
                break;
            case 2:
                popElement(&stack);
                break;
            case 3:
                element = Peek(stack);
                if (element != -1)
                    printf("Top element is: %d\n", element);
                break;
            case 4:
                if (IsEmpty(stack)) printf("Stack is empty.\n");
                else printf("Stack is not empty.\n");
                break;
            case 5:
                if (IsFull(stack)) printf("Stack is full.\n");
                else printf("Stack is not full.\n");
                break;
            case 6:
                destroyStack(&stack);
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 6);

    return 0;
}
