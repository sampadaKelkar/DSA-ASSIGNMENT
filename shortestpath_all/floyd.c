#include "floyd.h"

FGraphType createFGraph(int vertices) {
    FGraphType g = (FGraphType)malloc(sizeof(FGraph));
    g->vertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->matrix[i][j] = 0;
        }
    }
    return g;
}

FGraphType addFEdge(FGraphType graph, int src, int dest, int weight) {
    graph->matrix[src][dest] = weight;
    return graph;
}

void displayFGraph(FGraphType graph) {
    printf("\nFloyd Graph Adjacency Matrix:\n");
    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            printf("%d ", graph->matrix[i][j]);
        }
        printf("\n");
    }
}

void floydWarshall(FGraphType graph) {
    int dist[MAX_VERTICES][MAX_VERTICES];
    int i, j, k;
    int v = graph->vertices;

    for(i = 0; i < v; i++) {
        for(j = 0; j < v; j++) {
            if(graph->matrix[i][j] == 0 && i != j)
                dist[i][j] = INF;
            else
                dist[i][j] = graph->matrix[i][j];
        }
    }

    for(k = 0; k < v; k++) {
        for(i = 0; i < v; i++) {
            for(j = 0; j < v; j++) {
                if(dist[i][k] != INF && dist[k][j] != INF &&
                   dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    printf("\nFloyd Warshall Result:\n");
    for(i = 0; i < v; i++) {
        for(j = 0; j < v; j++) {
            if(dist[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }
}

void deleteFGraph(FGraphType graph) {
    if (graph)
        free(graph);
}