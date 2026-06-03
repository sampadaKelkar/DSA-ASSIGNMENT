#include <stdio.h>
#include <time.h>
#include "dijkstra_adt.h"
#include "kruskals_adt.h"

int main()
{
    DGraphType dg = NULL;
    GraphType kg = NULL;
    int ch, v, s, d, w, src;

    double dijkstra_time = 0;
    double kruskal_time = 0;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Create Graph\n");
        printf("2. Add Edge\n");
        printf("3. Display Graph\n");
        printf("4. Run Dijkstra\n");
        printf("5. Run Kruskal\n");
        printf("6. Compare\n");
        printf("0. Exit\n");
        printf("========================\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("Enter number of vertices: ");
                scanf("%d", &v);

                dg = createDGraph(v);
                kg = createGraph(v);

                printf("Graphs created!\n");
                break;

            case 2:
                if (!dg || !kg) {
                    printf("Create graph first!\n");
                    break;
                }

                printf("Enter src dest weight: ");
                scanf("%d %d %d", &s, &d, &w);

                addDEdge(dg, s, d, w);        // directed
                addEdge(kg, s, d, w);         // undirected

                printf("Edge added!\n");
                break;

            case 3:
                printf("\n--- Dijkstra Graph (Matrix) ---\n");
                displayGraph(dg);
                break;

            case 4:
            {
                if (!dg) {
                    printf("Create graph first!\n");
                    break;
                }

                printf("Enter source: ");
                scanf("%d", &src);

                clock_t start = clock();
                dijkstra(dg, src);
                clock_t end = clock();

                dijkstra_time = (double)(end - start) / CLOCKS_PER_SEC;
                printf("Time: %lf seconds\n", dijkstra_time);
                break;
            }

            case 5:
            {
                if (!kg) {
                    printf("Create graph first!\n");
                    break;
                }

                clock_t start = clock();
                MSTResult res = kruskalMST(kg);
                clock_t end = clock();

                displayMST(res);

                kruskal_time = (double)(end - start) / CLOCKS_PER_SEC;
                printf("Time: %lf seconds\n", kruskal_time);
                break;
            }

            case 6:
                printf("\n====== COMPARISON ======\n");
                printf("Algorithm   | Time (seconds)\n");
                printf("----------------------------\n");
                printf("Dijkstra    | %lf\n", dijkstra_time);
                printf("Kruskal     | %lf\n", kruskal_time);
                printf("----------------------------\n");
                break;

            case 0:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(ch != 0);

    return 0;
}