#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "pq_adt.h"

int main()
{
    LinkedListPQ* ll = NULL;
    HeapPQ* hp = NULL;

    int choice, n, data, priority;
    double ll_time = 0, hp_time = 0;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Create PQ\n");
        printf("2. Insert Elements\n");
        printf("3. Extract Min\n");
        printf("4. Compare\n");
        printf("5. Delete PQ\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                ll = createLinkedListPQ();
                hp = createHeapPQ();
                ll_time = 0;
                hp_time = 0;
                printf("PQ Created!\n");
                break;

            case 2:
                if (!ll || !hp) {
                    printf("Create PQ first!\n");
                    break;
                }

                printf("Enter number of elements: ");
                scanf("%d",&n);

                for(int i=0;i<n;i++){
                    printf("Enter data priority: ");
                    scanf("%d %d",&data,&priority);

                    clock_t s,e;

                    // 🔥 Repeat insertion many times to measure time
                    for(int k=0;k<1000;k++){
                        s = clock();
                        insertLinkedListPQ(ll,data,priority);
                        e = clock();
                        ll_time += (double)(e-s)/CLOCKS_PER_SEC;
                    }

                    for(int k=0;k<1000;k++){
                        s = clock();
                        insertHeapPQ(hp,data,priority);
                        e = clock();
                        hp_time += (double)(e-s)/CLOCKS_PER_SEC;
                    }
                }

                printf("Elements inserted (with repeated timing)!\n");
                break;

            case 3:
                if (!ll || !hp) {
                    printf("Create PQ first!\n");
                    break;
                }

                printf("LL Extract: %d\n", extractMinLinkedListPQ(ll));
                printf("Heap Extract: %d\n", extractMinHeapPQ(hp));
                break;

            case 4:
                printf("\n--- COMPARISON ---\n");
                printf("Structure   | Time (seconds)\n");
                printf("----------------------------\n");
                printf("LinkedList  | %lf\n", ll_time);
                printf("Heap        | %lf\n", hp_time);
                printf("----------------------------\n");
                break;

            case 5:
                if (ll) destroyLinkedListPQ(ll);
                if (hp) destroyHeapPQ(hp);
                ll = NULL;
                hp = NULL;
                printf("PQ Deleted!\n");
                break;

            case 0:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 0);

    return 0;
}