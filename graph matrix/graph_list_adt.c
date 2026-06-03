#include "graph_list_adt.h"

ListAdjNode* createListAdjNode(int d)
{
    ListAdjNode* n = malloc(sizeof(ListAdjNode));
    n->dest=d;
    n->next=NULL;
    return n;
}

ListGraphType createListGraph(int v)
{
    ListGraphType g = malloc(sizeof(ListGraphNode));
    g->vertices=v;

    for(int i=0;i<v;i++)
        g->array[i]=NULL;

    return g;
}

ListGraphType addListEdge(ListGraphType g,int s,int d)
{
    ListAdjNode* n = createListAdjNode(d);
    n->next = g->array[s];
    g->array[s]=n;

    n = createListAdjNode(s);
    n->next = g->array[d];
    g->array[d]=n;

    return g;
}

void displayListGraph(ListGraphType g)
{
    printf("\nAdjacency List:\n");
    for(int i=0;i<g->vertices;i++){
        printf("%d -> ",i);
        ListAdjNode* temp=g->array[i];
        while(temp){
            printf("%d ",temp->dest);
            temp=temp->next;
        }
        printf("\n");
    }
}

ListGraphType destroyListGraph(ListGraphType g)
{
    for(int i=0;i<g->vertices;i++){
        ListAdjNode* temp=g->array[i];
        while(temp){
            ListAdjNode* t=temp;
            temp=temp->next;
            free(t);
        }
    }
    free(g);
    return NULL;
}