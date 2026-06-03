/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Kruskal's Algorithm (Minimum Spanning Tree) ----

   STRUCTURE:

   Graph is represented using an Edge List.

   Each graph has:
     1. vertices  -> number of vertices
     2. edgeCount -> number of edges currently added
     3. edges[]   -> array of Edge structs (src, dest, weight)

   Union-Find (Disjoint Set Union) is used internally:
     1. parent[]  -> parent of each vertex
     2. rank[]    -> rank for union by rank optimization

   MSTResult stores the output:
     1. mstEdges[] -> edges selected in MST
     2. edgeCount  -> number of edges in MST
     3. totalCost  -> total weight of MST

   GraphType is a pointer to GraphNode.
   If graph is empty -> GraphType is NULL.

   ----------------- OPERATIONS -----------------

   1. GraphType createGraph(int vertices);
      Purpose     : Create a new empty graph
      Precondition: vertices > 0
      Input       : vertices (int)
      Output      : graph (GraphType)
      Postcondition: Graph is created with 0 edges

   2. GraphType destroyGraph(GraphType graph);
      Purpose     : Free memory of graph
      Precondition: graph must exist
      Input       : graph (GraphType)
      Output      : graph (GraphType)
      Postcondition: Graph memory freed, graph becomes NULL

   3. GraphType addEdge(GraphType graph, int src, int dest, int weight);
      Purpose     : Add edge to graph
      Precondition: graph exists, src & dest valid
      Input       : graph, src, dest, weight
      Output      : graph (GraphType)
      Postcondition: Edge added to edge list

   4. void displayGraph(GraphType graph);
      Purpose     : Display edges of graph
      Precondition: graph exists
      Input       : graph (GraphType)
      Output      : None
      Postcondition: Edges printed

   5. MSTResult kruskalMST(GraphType graph);
      Purpose     : Find Minimum Spanning Tree using Kruskal
      Precondition: graph exists and is connected
      Input       : graph (GraphType)
      Output      : MSTResult
      Postcondition: MST computed using sorted edges + DSU

   6. void displayMST(MSTResult result);
      Purpose     : Display MST edges and cost
      Precondition: kruskalMST() called
      Input       : result (MSTResult)
      Output      : None
      Postcondition: MST printed

   ============================================================ */

#ifndef KRUSKALS_ADT_H
#define KRUSKALS_ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Constants ---- */
#define MAX_VERTICES 20
#define MAX_EDGES    200

typedef int weightType;

/* ---- Edge ---- */
typedef struct {
    int src, dest, weight;
} Edge;

/* ---- Graph ---- */
typedef struct {
    int vertices;
    int edgeCount;
    Edge edges[MAX_EDGES];
} GraphNode;

typedef GraphNode* GraphType;

/* ---- DSU ---- */
typedef struct {
    int parent[MAX_VERTICES];
    int rank[MAX_VERTICES];
} DSU;

/* ---- MST Result ---- */
typedef struct {
    Edge mstEdges[MAX_VERTICES];
    int edgeCount;
    int totalCost;
} MSTResult;

/* ---- Function Prototypes ---- */
GraphType createGraph(int vertices);
GraphType destroyGraph(GraphType graph);
GraphType addEdge(GraphType graph, int src, int dest, int weight);
void displayGraph(GraphType graph);

MSTResult kruskalMST(GraphType graph);
void displayMST(MSTResult result);

#endif