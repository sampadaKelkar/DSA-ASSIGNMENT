#include <stdio.h>
#include "dijkstra.h"
#include "floyd.h"

int main() {
    DGraphType graph = NULL;
    FGraphType fgraph = NULL;
    int choice, v, src, dest, wt, source;

    do {
        printf("\n--- GRAPH MENU ---\n");
        printf("1. Create Graph\n");
        printf("2. Add Edge\n");
        printf("3. Display Graph\n");
        printf("4. Dijkstra\n");
        printf("5. Floyd Warshall\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter vertices: ");
            scanf("%d", &v);
            fgraph = createFGraph(v);
            graph = createDGraph(v);
            break;

        case 2:
            printf("Enter src dest weight: ");
            scanf("%d %d %d", &src, &dest, &wt);
            graph = addDEdge(graph, src, dest, wt);
            fgraph = addFEdge(fgraph, src, dest, wt);
            break;

        case 3:
            if (graph) displayDGraph(graph);
            if (fgraph) displayFGraph(fgraph);
            break;

        case 4:
            printf("Enter source: ");
            scanf("%d", &source);
            dijkstra(graph, source);
            break;

        case 5:
            floydWarshall(fgraph);
            break;

        case 6:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice\n");
        }

    } while (choice != 6);

    return 0;
}