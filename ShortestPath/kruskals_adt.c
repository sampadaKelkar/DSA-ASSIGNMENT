#include "kruskals_adt.h"

/* Create Graph */
GraphType createGraph(int v)
{
    GraphType g = malloc(sizeof(GraphNode));
    g->vertices = v;
    g->edgeCount = 0;
    return g;
}

/* Add Edge */
GraphType addEdge(GraphType g, int s, int d, int w)
{
    g->edges[g->edgeCount].src = s;
    g->edges[g->edgeCount].dest = d;
    g->edges[g->edgeCount].weight = w;
    g->edgeCount++;
    return g;
}

/* DSU Functions */
static void initDSU(DSU *d, int v)
{
    for(int i=0;i<v;i++){
        d->parent[i]=i;
        d->rank[i]=0;
    }
}

static int find(DSU *d,int x)
{
    if(d->parent[x]!=x)
        d->parent[x]=find(d,d->parent[x]);
    return d->parent[x];
}

static int unite(DSU *d,int x,int y)
{
    int rx=find(d,x), ry=find(d,y);

    if(rx==ry) return 0;

    if(d->rank[rx]<d->rank[ry])
        d->parent[rx]=ry;
    else if(d->rank[rx]>d->rank[ry])
        d->parent[ry]=rx;
    else{
        d->parent[ry]=rx;
        d->rank[rx]++;
    }
    return 1;
}

/* Comparator */
static int cmp(const void *a,const void *b)
{
    return ((Edge*)a)->weight - ((Edge*)b)->weight;
}

/* Kruskal */
MSTResult kruskalMST(GraphType g)
{
    MSTResult res = {0,0};

    Edge sorted[MAX_EDGES];
    memcpy(sorted,g->edges,sizeof(Edge)*g->edgeCount);
    qsort(sorted,g->edgeCount,sizeof(Edge),cmp);

    DSU d;
    initDSU(&d,g->vertices);

    for(int i=0;i<g->edgeCount;i++){
        if(unite(&d,sorted[i].src,sorted[i].dest)){
            res.mstEdges[res.edgeCount++] = sorted[i];
            res.totalCost += sorted[i].weight;

            if(res.edgeCount == g->vertices-1)
                break;
        }
    }
    return res;
}

/* Display MST */
void displayMST(MSTResult r)
{
    printf("\nMST:\n");
    for(int i=0;i<r.edgeCount;i++)
        printf("%d -- %d (%d)\n",
               r.mstEdges[i].src,
               r.mstEdges[i].dest,
               r.mstEdges[i].weight);

    printf("Total Cost = %d\n", r.totalCost);
}