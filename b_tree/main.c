#include "btree.h"

/* comparison functions */

int int_cmp(const void *a, const void *b)
{
    int x = *(int*)a;
    int y = *(int*)b;

    if(x < y) return -1;
    if(x > y) return 1;
    return 0;
}

void int_print(const void *a)
{
    printf("%d ", *(int*)a);
}


int main()
{
    btree bt;
    int t = 2;
    int choice;
    int key;

    bt = create_btree(t, sizeof(int), int_cmp, int_print);

    while(1)
    {
        printf("\n\n------ B TREE MENU ------\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display\n");
        printf("4. Height\n");
        printf("5. Count\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter key: ");
                scanf("%d",&key);
                insert_key(bt,&key);
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d",&key);

                if(search_key(bt,&key))
                    printf("Key Found\n");
                else
                    printf("Key Not Found\n");
                break;

            case 3:
                printf("BTree Elements: ");
                display_btree(bt);
                printf("\n");
                break;

            case 4:
                printf("Height = %d\n", btree_height(bt));
                break;

            case 5:
                printf("Total Keys = %d\n", btree_count(bt));
                break;

            case 6:
                destroy_btree(bt);
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }
}