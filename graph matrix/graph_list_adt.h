/* ============================================================
   ---- Graph using Adjacency List ----

   STRUCTURE:

   Graph is represented using linked lists.

   Each graph has:
     1. vertices -> number of vertices
     2. array[]  -> array of linked list heads

   Each node:
     - dest -> connected vertex
     - next -> next node

   ----------------- OPERATIONS -----------------

   Same as matrix (create, addEdge, display, destroy)

   ============================================================ */

#ifndef LIST_ADT_H
#define LIST_ADT_H

#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct ListAdjNode{
    int dest;
    struct ListAdjNode* next;
}ListAdjNode;

typedef struct ListGraphNode{
    int vertices;
    ListAdjNode* array[MAX];
}ListGraphNode;

typedef ListGraphNode* ListGraphType;

ListGraphType createListGraph(int v);
ListGraphType addListEdge(ListGraphType g,int s,int d);
void displayListGraph(ListGraphType g);
ListGraphType destroyListGraph(ListGraphType g);

#endif