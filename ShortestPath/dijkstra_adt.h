/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Dijkstra's Algorithm (Shortest Path) ----

   STRUCTURE :

   Graph is represented using an Adjacency Matrix.

   Each graph has :
     1. vertices  -> number of vertices
     2. matrix[][] -> weight of edges between vertices

   DGraphType is a pointer to DGraph structure.
   If graph is empty == DGraphType is NULL.

   Additional Arrays used in Dijkstra:
     1. dist[]    -> stores shortest distance from source
     2. visited[] -> keeps track of visited vertices

   ----------------- OPERATIONS -----------------

   1. DGraphType createDGraph(int vertices);
      Purpose     : Create a new empty directed graph
      Precondition: vertices > 0
      Input       : vertices (int)
      Output      : graph (DGraphType)
      Postcondition: Graph created with all weights initialized to 0

   2. DGraphType addDEdge(DGraphType graph, int src, int dest, int weight);
      Purpose     : Add a directed weighted edge
      Precondition: graph exists; src & dest valid
      Input       : graph, src (int), dest (int), weight (int)
      Output      : graph (DGraphType)
      Postcondition: matrix[src][dest] updated with weight

   3. void displayGraph(DGraphType graph);
      Purpose     : Display adjacency matrix
      Precondition: graph exists
      Input       : graph
      Output      : None
      Postcondition: matrix printed to stdout

   4. void dijkstra(DGraphType graph, int source);
      Purpose     : Compute shortest path from source vertex
      Precondition: graph exists and source valid
      Input       : graph, source (int)
      Output      : None (prints shortest distances)
      Postcondition: dist[] contains shortest path values

   ============================================================ */

#ifndef DIJKSTRA_ADT_H
#define DIJKSTRA_ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* ---- Constants ---- */
#define MAX_VERTICES 20

/* ---- Graph Structure ---- */
typedef struct {
    int vertices;
    int matrix[MAX_VERTICES][MAX_VERTICES];
} DGraph;

typedef DGraph* DGraphType;

/* ---- Function Prototypes ---- */

DGraphType createDGraph(int vertices);

DGraphType addDEdge(DGraphType graph, int src, int dest, int weight);

void displayGraph(DGraphType graph);

void dijkstra(DGraphType graph, int source);

#endif /* DIJKSTRA_ADT_H */