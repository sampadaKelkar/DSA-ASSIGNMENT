#include <stdio.h>
#include "kruskals_adt.h"

/* ============================================================
   Menu display
   ============================================================ */
static void displayMenu(void)
{
    printf("\n========== Kruskal's Algorithm Menu ==========\n");
    printf("  1. Create Graph\n");
    printf("  2. Add Edge\n");
    printf("  3. Display Graph (Edge List)\n");
    printf("  4. Run Kruskal's MST\n");
    printf("  5. Destroy Graph\n");
    printf("  0. Exit\n");
    printf("===============================================\n");
    printf("Enter choice: ");
}

/* ============================================================
   Main
   ============================================================ */
int main(void)
{
    GraphType graph    = NULL;
    MSTResult mstResult;
    int       choice;

    printf("Welcome to Kruskal's Algorithm ADT\n");
    printf("Author : Sampada Kelkar | Roll No : 2540\n");

    do {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (choice) {

        /* ---- 1. Create graph ---- */
        case 1: {
            if (graph != NULL) {
                graph = destroyGraph(graph);
                printf("Previous graph destroyed.\n");
            }
            int v;
            printf("Enter number of vertices (max %d): ", MAX_VERTICES);
            scanf("%d", &v);
            getchar();
            graph = createGraph(v);
            if (graph)
                printf("Graph created with %d vertices (labeled 0 to %d).\n", v, v - 1);
            break;
        }

        /* ---- 2. Add edge ---- */
        case 2:
            if (!graph) { printf("No graph. Use option 1 first.\n"); break; }
            {
                int src, dest, wt;
                printf("Enter src dest weight: ");
                scanf("%d %d %d", &src, &dest, &wt);
                getchar();
                graph = addEdge(graph, src, dest, wt);
                if (graph)
                    printf("Edge %d -- %d  (weight %d) added.\n", src, dest, wt);
            }
            break;

        /* ---- 3. Display graph ---- */
        case 3:
            if (!graph) printf("No graph. Use option 1 first.\n");
            else        displayGraph(graph);
            break;

        /* ---- 4. Run Kruskal's MST ---- */
        case 4:
            if (!graph) { printf("No graph. Use option 1 first.\n"); break; }
            mstResult = kruskalMST(graph);
            displayMST(mstResult);
            break;

        /* ---- 5. Destroy graph ---- */
        case 5:
            if (!graph) { printf("Graph is already empty.\n"); break; }
            graph    = destroyGraph(graph);
            printf("Graph destroyed successfully.\n");
            break;

        /* ---- 0. Exit ---- */
        case 0:
            if (graph) graph = destroyGraph(graph);
            printf("Exiting Kruskal's Algorithm program. Goodbye!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}