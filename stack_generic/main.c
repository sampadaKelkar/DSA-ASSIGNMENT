#include "stack_functions.h"
#include <string.h>
#include <stdio.h>
int main() {
    int datatype, choice, maxsize;

    printf("Select Data Type:\n");
    printf("1. Integer\n2. Character\n3. String\n");
    scanf("%d", &datatype);

    printf("Enter stack size: ");
    scanf("%d", &maxsize);

    stackType stack;

    if (datatype == 1)
        stack = CreateStack(maxsize, sizeof(int));
    else if (datatype == 2)
        stack = CreateStack(maxsize, sizeof(char));
    else
        stack = CreateStack(maxsize, sizeof(char) * 50);

    do {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. IsEmpty\n5. IsFull\n6. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            if (datatype == 1) {
                int x;
                printf("Enter integer: ");
                scanf("%d", &x);
                pushElement(&stack, &x);
            }
            else if (datatype == 2) {
                char c;
                printf("Enter character: ");
                scanf(" %c", &c);
                pushElement(&stack, &c);
            }
            else {
                char str[50];
                printf("Enter string: ");
                scanf("%s", str);
                pushElement(&stack, str);
            }
        }
        else if (choice == 2)
            popElement(&stack);
        else if (choice == 3)
            peek(&stack);
        else if (choice == 4)
            printf(IsEmpty(&stack) ? "Stack is Empty\n" : "Stack is Not Empty\n");
        else if (choice == 5)
            printf(IsFull(&stack) ? "Stack is Full\n" : "Stack is Not Full\n");

    } while (choice != 6);

    destroyStack(&stack);
    return 0;
}
