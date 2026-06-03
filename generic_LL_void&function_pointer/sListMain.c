#include "slist.h"
#include <string.h>

/*================ INTEGER FUNCTIONS =================*/
void printInt(void *data) {
    printf("%d -> ", *(int *)data);
}
int compareInt(void *a, void *b) {
    return (*(int *)a - *(int *)b);
}
void freeInt(void *data) {
    free(data);
}

/*================ FLOAT FUNCTIONS =================*/
void printFloat(void *data) {
    printf("%.2f -> ", *(float *)data);
}
int compareFloat(void *a, void *b) {
    float x = *(float *)a;
    float y = *(float *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
void freeFloat(void *data) {
    free(data);
}

/*================ CHAR FUNCTIONS =================*/
void printChar(void *data) {
    printf("%c -> ", *(char *)data);
}
int compareChar(void *a, void *b) {
    return (*(char *)a - *(char *)b);
}
void freeChar(void *data) {
    free(data);
}

/*================ STRING FUNCTIONS =================*/
void printString(void *data) {
    printf("%s -> ", (char *)data);
}
int compareString(void *a, void *b) {
    return strcmp((char *)a, (char *)b);
}
void freeString(void *data) {
    free(data);
}

/*================ MAIN =================*/
int main() {
    slisttype list = createList();
    int typeChoice, menuChoice;

    printf("Select Data Type:\n");
    printf("1. Integer\n2. Float\n3. Char\n4. String\n");
    scanf("%d", &typeChoice);
    while (getchar() != '\n');   // clear buffer

    do {
        printf("\nMENU\n");
        printf("1. Insert\n2. Delete\n3. Search\n4. Display\n5. Exit\n");
        scanf("%d", &menuChoice);
        while (getchar() != '\n');   // clear buffer

        switch (typeChoice) {

        /*================ INTEGER LIST =================*/
        case 1: {
            int key;
            switch (menuChoice) {
                case 1: {
                    int *x = malloc(sizeof(int));
                    printf("Enter integer: ");
                    scanf("%d", x);
                    list = insertEnd(list, x);
                    break;
                }
                case 2:
                    printf("Enter integer to delete: ");
                    scanf("%d", &key);
                    list = deleteElement(list, &key, compareInt, freeInt);
                    break;

                case 3:
                    printf("Enter integer to search: ");
                    scanf("%d", &key);
                    if (searchElement(list, &key, compareInt))
                        printf("Found\n");
                    else
                        printf("Not Found\n");
                    break;

                case 4:
                    displayList(list, printInt);
                    break;
            }
            break;
        }

        /*================ FLOAT LIST =================*/
        case 2: {
            float key;
            switch (menuChoice) {
                case 1: {
                    float *x = malloc(sizeof(float));
                    printf("Enter float: ");
                    scanf("%f", x);
                    list = insertEnd(list, x);
                    break;
                }
                case 2:
                    printf("Enter float to delete: ");
                    scanf("%f", &key);
                    list = deleteElement(list, &key, compareFloat, freeFloat);
                    break;

                case 3:
                    printf("Enter float to search: ");
                    scanf("%f", &key);
                    if (searchElement(list, &key, compareFloat))
                        printf("Found\n");
                    else
                        printf("Not Found\n");
                    break;

                case 4:
                    displayList(list, printFloat);
                    break;
            }
            break;
        }

        /*================ CHAR LIST =================*/
        case 3: {
            char key;
            switch (menuChoice) {
                case 1: {
                    char *x = malloc(sizeof(char));
                    printf("Enter character: ");
                    scanf(" %c", x);
                    list = insertEnd(list, x);
                    break;
                }
                case 2:
                    printf("Enter char to delete: ");
                    scanf(" %c", &key);
                    list = deleteElement(list, &key, compareChar, freeChar);
                    break;

                case 3:
                    printf("Enter char to search: ");
                    scanf(" %c", &key);
                    if (searchElement(list, &key, compareChar))
                        printf("Found\n");
                    else
                        printf("Not Found\n");
                    break;

                case 4:
                    displayList(list, printChar);
                    break;
            }
            break;
        }

        /*================ STRING LIST =================*/
        case 4: {
            char key[50];
            switch (menuChoice) {

                case 1: {   // Insert
                    char *str = malloc(50);
                    printf("Enter string: ");

                    fgets(str, 50, stdin);
                    str[strcspn(str, "\n")] = '\0';

                    list = insertEnd(list, str);
                    break;
                }

                case 2: {   // Delete
                    printf("Enter string to delete: ");

                    fgets(key, 50, stdin);
                    key[strcspn(key, "\n")] = '\0';

                    list = deleteElement(list, key, compareString, freeString);
                    break;
                }

                case 3: {   // Search
                    printf("Enter string to search: ");

                    fgets(key, 50, stdin);
                    key[strcspn(key, "\n")] = '\0';

                    if (searchElement(list, key, compareString))
                        printf("Found\n");
                    else
                        printf("Not Found\n");
                    break;
                }

                case 4:
                    displayList(list, printString);
                    break;
            }
            break;
        }
        }

    } while (menuChoice != 5);

    return 0;
}
