#include "dijkstra_adt.h"

DGraphType createDGraph(int v)
{
    DGraphType g = malloc(sizeof(DGraph));
    g->vertices = v;

    for(int i=0;i<v;i++)
        for(int j=0;j<v;j++)
            g->matrix[i][j] = 0;

    return g;
}

DGraphType addDEdge(DGraphType g,int s,int d,int w)
{
    g->matrix[s][d] = w; // directed
    return g;
}

void dijkstra(DGraphType g,int src)
{
    int dist[MAX_VERTICES], visited[MAX_VERTICES] = {0};

    for(int i=0;i<g->vertices;i++)
        dist[i]=INT_MAX;

    dist[src]=0;

    for(int count=0; count<g->vertices-1; count++){
        int min=INT_MAX, u=-1;

        for(int i=0;i<g->vertices;i++)
            if(!visited[i] && dist[i]<min){
                min=dist[i];
                u=i;
            }

        visited[u]=1;

        for(int v=0; v<g->vertices; v++){
            if(!visited[v] && g->matrix[u][v] &&
               dist[u]+g->matrix[u][v] < dist[v])
                dist[v]=dist[u]+g->matrix[u][v];
        }
    }

    printf("\nShortest distances from %d:\n",src);
    for(int i=0;i<g->vertices;i++)
        printf("%d -> %d\n",i,dist[i]);
}

void displayGraph(DGraphType g)
{
    for(int i=0;i<g->vertices;i++){
        for(int j=0;j<g->vertices;j++)
            printf("%d ",g->matrix[i][j]);
        printf("\n");
    }
}