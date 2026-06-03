#include <stdio.h>
#include <time.h>
#include "graph_matrix_adt.h"
#include "graph_list_adt.h"

int main()
{
    MatrixGraphType matrixGraph = NULL;
    ListGraphType listGraph   = NULL;

    int choice, v, src, dest, edges;
    double matrixTime = 0, listTime = 0;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Create Graph\n");
        printf("2. Add Edges\n");
        printf("3. Display Graphs\n");
        printf("4. Compare (Matrix vs List)\n");
        printf("5. Delete Graph\n");
        printf("0. Exit\n");
        printf("============================\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter number of vertices: ");
                scanf("%d", &v);

                matrixGraph = createMatrixGraph(v);
                listGraph   = createListGraph(v);

                printf("Graphs created successfully!\n");
                break;

            case 2:
                if (!matrixGraph || !listGraph) {
                    printf("Create graph first!\n");
                    break;
                }

                printf("Enter number of edges: ");
                scanf("%d", &edges);

                for (int i = 0; i < edges; i++) {
                    printf("Enter src dest: ");
                    scanf("%d %d", &src, &dest);

                    clock_t start, end;

                    // Matrix timing
                    start = clock(); //
                    addMatrixEdge(matrixGraph, src, dest); //
                    end = clock();
                    matrixTime += (double)(end - start) / CLOCKS_PER_SEC;

                    // List timing
                    start = clock(); //
                    addListEdge(listGraph, src, dest); //
                    end = clock();
                    listTime += (double)(end - start) / CLOCKS_PER_SEC;
                }

                printf("Edges added!\n");
                break;

            case 3:
                if (!matrixGraph || !listGraph) {
                    printf("Graph not created!\n");
                    break;
                }

                printf("\n--- Adjacency Matrix ---\n");
                displayMatrixGraph(matrixGraph);

                printf("\n--- Adjacency List ---\n");
                displayListGraph(listGraph);
                break;

            case 4:
                printf("\n====== COMPARISON ======\n");
                printf("Representation | Time Taken (seconds)\n");
                printf("-------------------------------------\n");
                printf("Adj Matrix     | %.8lf\n", matrixTime);
                printf("Adj List       | %.8lf\n", listTime);
                printf("-------------------------------------\n");

                printf("\nTHEORETICAL COMPARISON:\n");
                printf("Matrix: Space O(V^2), Fast edge check\n");
                printf("List  : Space O(V+E), Better for sparse graph\n");
                break;

            case 5:
                matrixGraph = destroyMatrixGraph(matrixGraph);
                listGraph   = destroyListGraph(listGraph);
                printf("Graphs deleted!\n");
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