#include "slist.h"
#include <string.h>   // for strcmp

/* ================= INT FUNCTIONS ================= */
int cmp_int(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

void print_int(const void *data)
{
    printf("%d", *(int *)data);
}


/* ================= CHAR FUNCTIONS ================= */
int cmp_char(const void *a, const void *b)
{
    return (*(char *)a - *(char *)b);
}

void print_char(const void *data)
{
    printf("%c", *(char *)data);
}


/* ================= STRING FUNCTIONS ================= */
int cmp_str(const void *a, const void *b)
{
    return strcmp((char *)a, (char *)b);
}

void print_str(const void *data)
{
    printf("%s", (char *)data);
}


int main()
{
    slist list = NULL;
    int dtype, choice;

    /* -------- DATA TYPE SELECTION -------- */
    printf("Choose Data Type:\n");
    printf("1. Integer\n2. Character\n3. String\n");
    printf("Enter choice: ");
    scanf("%d", &dtype);

    if (dtype == 1)
        list = create_slist(sizeof(int), cmp_int, print_int);
    else if (dtype == 2)
        list = create_slist(sizeof(char), cmp_char, print_char);
    else if (dtype == 3)
        list = create_slist(20, cmp_str, print_str);
    else
    {
        printf("Invalid data type\n");
        return 0;
    }

    /* -------- MENU DRIVEN OPERATIONS -------- */
    do
    {
        printf("\n===== MENU =====\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1)   /* INSERT */
        {
            if (dtype == 1)
            {
                int x;
                printf("Enter integer: ");
                scanf("%d", &x);
                insert_element(list, &x);
            }
            else if (dtype == 2)
            {
                char c;
                printf("Enter character: ");
                scanf(" %c", &c);
                insert_element(list, &c);
            }
            else
            {
                char str[20];
                printf("Enter string: ");
                scanf("%19s", str);
                insert_element(list, str);
            }
        }
        else if (choice == 2)   /* DELETE */
        {
            if (dtype == 1)
            {
                int x;
                printf("Enter integer to delete: ");
                scanf("%d", &x);
                delete_element(list, &x);
            }
            else if (dtype == 2)
            {
                char c;
                printf("Enter character to delete: ");
                scanf(" %c", &c);
                delete_element(list, &c);
            }
            else
            {
                char str[20];
                printf("Enter string to delete: ");
                scanf("%19s", str);
                delete_element(list, str);
            }
        }
        else if (choice == 3)   /* SEARCH */
        {
            void *res;

            if (dtype == 1)
            {
                int x;
                printf("Enter integer to search: ");
                scanf("%d", &x);
                res = search_element(list, &x);
            }
            else if (dtype == 2)
            {
                char c;
                printf("Enter character to search: ");
                scanf(" %c", &c);
                res = search_element(list, &c);
            }
            else
            {
                char str[20];
                printf("Enter string to search: ");
                scanf("%19s", str);
                res = search_element(list, str);
            }

            if (res)
                printf("Element FOUND\n");
            else
                printf("Element NOT FOUND\n");
        }
        else if (choice == 4)   /* DISPLAY */
        {
            printf("\nList Elements:\n");
            display_list(list);
        }

    } while (choice != 5);

    list = destroylist(list);
    return 0;
}
