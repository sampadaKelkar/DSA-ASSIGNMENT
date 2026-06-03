#include "dijkstra.h"

DGraphType createDGraph(int vertices) {
    DGraphType g = (DGraphType)malloc(sizeof(DGraph));
    g->vertices = vertices;

    for (int i = 0; i < vertices; i++)
        for (int j = 0; j < vertices; j++)
            g->matrix[i][j] = 0;

    return g;
}

DGraphType addDEdge(DGraphType g, int src, int dest, int weight) {
    g->matrix[src][dest] = weight;
    return g;
}

void displayDGraph(DGraphType g) {
    for (int i = 0; i < g->vertices; i++) {
        for (int j = 0; j < g->vertices; j++)
            printf("%d ", g->matrix[i][j]);
        printf("\n");
    }
}

int minDist(int dist[], int visited[], int v) {
    int min = INT_MAX, index = -1;
    for (int i = 0; i < v; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

void dijkstra(DGraphType g, int src) {
    int v = g->vertices;
    int dist[MAX_VERTICES], visited[MAX_VERTICES];

    for (int i = 0; i < v; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < v - 1; count++) {
        int u = minDist(dist, visited, v);
        visited[u] = 1;

        for (int i = 0; i < v; i++) {
            if (!visited[i] && g->matrix[u][i] &&
                dist[u] != INT_MAX &&
                dist[u] + g->matrix[u][i] < dist[i]) {
                dist[i] = dist[u] + g->matrix[u][i];
            }
        }
    }

    printf("Shortest distances from %d:\n", src);
    for (int i = 0; i < v; i++)
        printf("%d -> %d\n", i, dist[i]);
}

void deleteDGraph(DGraphType graph) {
    if (graph)
        free(graph);
}