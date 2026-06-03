#include "kruskals_adt.h"

/* ---- Create Graph ---- */
GraphType createGraph(int vertices)
{
    if (vertices <= 0 || vertices > MAX_VERTICES)
        return NULL;

    GraphType g = (GraphType)malloc(sizeof(GraphNode));
    g->vertices = vertices;
    g->edgeCount = 0;
    return g;
}

/* ---- Destroy Graph ---- */
GraphType destroyGraph(GraphType graph)
{
    if (graph) free(graph);
    return NULL;
}

/* ---- Add Edge ---- */
GraphType addEdge(GraphType graph, int src, int dest, int weight)
{
    if (!graph) return NULL;

    graph->edges[graph->edgeCount].src = src;
    graph->edges[graph->edgeCount].dest = dest;
    graph->edges[graph->edgeCount].weight = weight;
    graph->edgeCount++;

    return graph;
}

/* ---- Display Graph ---- */
void displayGraph(GraphType graph)
{
    printf("\nEdges:\n");
    for (int i = 0; i < graph->edgeCount; i++)
        printf("%d -- %d  (%d)\n",
               graph->edges[i].src,
               graph->edges[i].dest,
               graph->edges[i].weight);
}

/* ---- DSU ---- */
static void dsuInit(DSU *d, int v)
{
    for (int i = 0; i < v; i++) {
        d->parent[i] = i;
        d->rank[i] = 0;
    }
}

static int dsuFind(DSU *d, int x)
{
    if (d->parent[x] != x)
        d->parent[x] = dsuFind(d, d->parent[x]);
    return d->parent[x];
}

static int dsuUnion(DSU *d, int x, int y)
{
    int rx = dsuFind(d, x);
    int ry = dsuFind(d, y);

    if (rx == ry) return 0;

    if (d->rank[rx] < d->rank[ry])
        d->parent[rx] = ry;
    else if (d->rank[rx] > d->rank[ry])
        d->parent[ry] = rx;
    else {
        d->parent[ry] = rx;
        d->rank[rx]++;
    }
    return 1;
}

/* ---- Sort ---- */
static int compareEdges(const void *a, const void *b)
{
    return ((Edge*)a)->weight - ((Edge*)b)->weight;
}

/* ---- Kruskal ---- */
MSTResult kruskalMST(GraphType graph)
{
    MSTResult res = { .edgeCount = 0, .totalCost = 0 };

    Edge sorted[MAX_EDGES];
    memcpy(sorted, graph->edges, sizeof(Edge)*graph->edgeCount);
    qsort(sorted, graph->edgeCount, sizeof(Edge), compareEdges);

    DSU d;
    dsuInit(&d, graph->vertices);

    for (int i = 0; i < graph->edgeCount; i++) {
        if (dsuUnion(&d, sorted[i].src, sorted[i].dest)) {
            res.mstEdges[res.edgeCount++] = sorted[i];
            res.totalCost += sorted[i].weight;

            if (res.edgeCount == graph->vertices - 1)
                break;
        }
    }
    return res;
}

/* ---- Display MST ---- */
void displayMST(MSTResult r)
{
    printf("\nMST:\n");
    for (int i = 0; i < r.edgeCount; i++)
        printf("%d -- %d  (%d)\n",
               r.mstEdges[i].src,
               r.mstEdges[i].dest,
               r.mstEdges[i].weight);

    printf("Total Cost = %d\n", r.totalCost);
}