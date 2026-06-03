
#include "prims_adt.h"

/* ============================================================
   1. createGraph
   ============================================================ */
GraphType createGraph(int vertices)
{
    if (vertices <= 0 || vertices > MAX_VERTICES) {
        fprintf(stderr, "createGraph: invalid vertex count %d (max %d)\n",
                vertices, MAX_VERTICES);
        return NULL;
    }

    GraphType graph = (GraphType)malloc(sizeof(GraphNode));
    if (!graph) {
        fprintf(stderr, "createGraph: memory allocation failed\n");
        return NULL;
    }

    graph->vertices = vertices;

    /* Initialize adjacency matrix to 0 (no edges) */
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++)
            graph->adjMatrix[i][j] = 0;

        /* Default vertex labels: 0, 1, 2 ... */
        snprintf(graph->vertexLabel[i], sizeof(graph->vertexLabel[i]), "%d", i);
    }

    return graph;
}

/* ============================================================
   2. destroyGraph
   ============================================================ */
GraphType destroyGraph(GraphType graph)
{
    if (graph) free(graph);
    return NULL;
}

/* ============================================================
   3. addEdge
   ============================================================ */
GraphType addEdge(GraphType graph, int src, int dest, int weight)
{
    if (!graph) { fprintf(stderr, "addEdge: graph is NULL\n"); return NULL; }
    if (src  < 0 || src  >= graph->vertices ||
        dest < 0 || dest >= graph->vertices) {
        fprintf(stderr, "addEdge: invalid vertex index\n");
        return graph;
    }
    if (weight <= 0) {
        fprintf(stderr, "addEdge: weight must be > 0\n");
        return graph;
    }

    graph->adjMatrix[src][dest]  = weight;
    graph->adjMatrix[dest][src]  = weight;   /* undirected */
    return graph;
}

/* ============================================================
   4. removeEdge
   ============================================================ */
GraphType removeEdge(GraphType graph, int src, int dest)
{
    if (!graph) { fprintf(stderr, "removeEdge: graph is NULL\n"); return NULL; }
    if (src  < 0 || src  >= graph->vertices ||
        dest < 0 || dest >= graph->vertices) {
        fprintf(stderr, "removeEdge: invalid vertex index\n");
        return graph;
    }

    graph->adjMatrix[src][dest] = 0;
    graph->adjMatrix[dest][src] = 0;
    return graph;
}

/* ============================================================
   5. displayGraph
   ============================================================ */
void displayGraph(GraphType graph)
{
    if (!graph) { printf("Graph is NULL.\n"); return; }

    int v = graph->vertices;
    printf("\nAdjacency Matrix (%d vertices):\n", v);

    /* Header row */
    printf("     ");
    for (int i = 0; i < v; i++)
        printf("%4s", graph->vertexLabel[i]);
    printf("\n     ");
    for (int i = 0; i < v; i++) printf("----");
    printf("\n");

    for (int i = 0; i < v; i++) {
        printf("%3s |", graph->vertexLabel[i]);
        for (int j = 0; j < v; j++) {
            if (graph->adjMatrix[i][j] == 0)
                printf("   0");
            else
                printf("%4d", graph->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

/* ============================================================
   HELPER : Find vertex with minimum key not yet in MST
   ============================================================ */
static int minKey(int key[], int inMST[], int vertices)
{
    int min = INF, minIdx = -1;
    for (int v = 0; v < vertices; v++) {
        if (!inMST[v] && key[v] < min) {
            min    = key[v];
            minIdx = v;
        }
    }
    return minIdx;
}

/* ============================================================
   6. primMST
   ============================================================ */
MSTResult primMST(GraphType graph)
{
    MSTResult result;
    result.totalCost = 0;

    if (!graph) {
        fprintf(stderr, "primMST: graph is NULL\n");
        for (int i = 0; i < MAX_VERTICES; i++) {
            result.parent[i] = -1;
            result.key[i]    = INF;
            result.inMST[i]  = 0;
        }
        return result;
    }

    int v = graph->vertices;

    /* Initialise */
    for (int i = 0; i < v; i++) {
        result.key[i]    = INF;
        result.inMST[i]  = 0;
        result.parent[i] = -1;
    }

    /* Start from vertex 0 */
    result.key[0] = 0;

    for (int count = 0; count < v - 1; count++) {
        /* Pick minimum key vertex not yet in MST */
        int u = minKey(result.key, result.inMST, v);
        if (u == -1) break;   /* graph not connected */

        result.inMST[u] = 1;

        /* Update key and parent for adjacent vertices */
        for (int w = 0; w < v; w++) {
            if (graph->adjMatrix[u][w] &&
                !result.inMST[w] &&
                graph->adjMatrix[u][w] < result.key[w]) {
                result.parent[w] = u;
                result.key[w]    = graph->adjMatrix[u][w];
            }
        }
    }

    /* Compute total cost */
    for (int i = 1; i < v; i++)
        if (result.key[i] != INF)
            result.totalCost += result.key[i];

    return result;
}

/* ============================================================
   7. displayMST
   ============================================================ */
void displayMST(GraphType graph, MSTResult result)
{
    if (!graph) { printf("Graph is NULL.\n"); return; }

    int v = graph->vertices;

    printf("\n===== Prim's MST Result =====\n");
    printf("%-10s %-10s %-10s\n", "Edge", "From", "Weight");
    printf("--------------------------------\n");

    for (int i = 1; i < v; i++) {
        if (result.parent[i] == -1) continue;
        printf("%-10s %-10s %-10d\n",
               graph->vertexLabel[result.parent[i]],
               graph->vertexLabel[i],
               graph->adjMatrix[result.parent[i]][i]);
    }

    printf("--------------------------------\n");
    printf("Total MST Cost : %d\n", result.totalCost);
    printf("=============================\n");
}
