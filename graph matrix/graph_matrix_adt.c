#include "graph_matrix_adt.h"

MatrixGraphType createMatrixGraph(int v)
{
    MatrixGraphType g = malloc(sizeof(MatrixGraphNode));
    g->vertices = v;

    for(int i=0;i<v;i++)
        for(int j=0;j<v;j++)
            g->matrix[i][j]=0;

    return g;
}

MatrixGraphType addMatrixEdge(MatrixGraphType g,int s,int d)
{
    g->matrix[s][d]=1;
    g->matrix[d][s]=1;
    return g;
}

void displayMatrixGraph(MatrixGraphType g)
{
    printf("\nAdjacency Matrix:\n");
    for(int i=0;i<g->vertices;i++){
        for(int j=0;j<g->vertices;j++)
            printf("%d ",g->matrix[i][j]);
        printf("\n");
    }
}

MatrixGraphType destroyMatrixGraph(MatrixGraphType g)
{
    free(g);
    return NULL;
}