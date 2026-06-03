/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Kruskal's Algorithm (Minimum Spanning Tree) ----

   STRUCTURE:

   Graph is represented using Edge List.

   Each graph has:
     1. vertices  -> number of vertices
     2. edgeCount -> number of edges
     3. edges[]   -> array of edges (src, dest, weight)

   DSU (Disjoint Set Union):
     1. parent[] -> parent of vertex
     2. rank[]   -> used for union by rank

   MSTResult:
     1. mstEdges[] -> edges in MST
     2. edgeCount  -> number of edges
     3. totalCost  -> total weight

   ----------------- OPERATIONS -----------------

   1. GraphType createGraph(int vertices);
      Purpose     : Create graph
      Precondition: vertices > 0
      Input       : vertices
      Output      : graph
      Postcondition: Empty graph created

   2. GraphType addEdge(GraphType graph, int src, int dest, int weight);
      Purpose     : Add edge
      Precondition: valid vertices
      Input       : src, dest, weight
      Output      : graph
      Postcondition: Edge added

   3. MSTResult kruskalMST(GraphType graph);
      Purpose     : Compute MST
      Precondition: graph exists
      Input       : graph
      Output      : MSTResult
      Postcondition: MST generated

   4. void displayMST(MSTResult result);
      Purpose     : Display MST
      Precondition: MST exists
      Input       : MSTResult
      Output      : printed result
      Postcondition: MST displayed

   ============================================================ */

#ifndef KRUSKALS_ADT_H
#define KRUSKALS_ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 20
#define MAX_EDGES 100

typedef struct {
    int src, dest, weight;
} Edge;

typedef struct {
    int vertices;
    int edgeCount;
    Edge edges[MAX_EDGES];
} GraphNode;

typedef GraphNode* GraphType;

typedef struct {
    int parent[MAX_VERTICES];
    int rank[MAX_VERTICES];
} DSU;

typedef struct {
    Edge mstEdges[MAX_VERTICES];
    int edgeCount;
    int totalCost;
} MSTResult;

/* Functions */
GraphType createGraph(int vertices);
GraphType addEdge(GraphType graph, int src, int dest, int weight);
MSTResult kruskalMST(GraphType graph);
void displayMST(MSTResult result);

#endif