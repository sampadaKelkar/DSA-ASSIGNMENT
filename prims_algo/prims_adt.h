/* Author : Sampada Kelkar
   Roll No : 2540
   Date    : 10/3/25
   ----Prim's Algorithm (Minimum Spanning Tree)----

   Structure :
   Graph is represented using an Adjacency Matrix.
   Each graph has :
     1. vertices    -> number of vertices in the graph
     2. adjMatrix   -> 2D weight matrix (0 means no edge)
     3. vertexLabel -> label/name of each vertex

   MSTResult stores the output of Prim's algorithm:
     1. parent  -> parent of each vertex in MST
     2. key     -> minimum weight edge connecting vertex to MST
     3. inMST   -> whether vertex is included in MST
     4. totalCost -> total weight of the MST

   GraphType is a pointer to GraphNode (the graph structure).
   If graph is empty == GraphType is NULL.

   ------OPERATIONS---------

   1. GraphType createGraph(int vertices);
      Purpose     : Create a new empty graph with given number of vertices
      Precondition: vertices > 0
      Input       : vertices (int)
      Output      : graph (GraphType)
      Postcondition: An empty graph is created with adjacency matrix set to 0

   2. GraphType destroyGraph(GraphType graph);
      Purpose     : Free all memory used by the graph
      Precondition: graph should exist
      Input       : graph (GraphType)
      Output      : graph (GraphType)
      Postcondition: All allocated memory is freed, graph becomes NULL

   3. GraphType addEdge(GraphType graph, int src, int dest, int weight);
      Purpose     : Add an undirected weighted edge between two vertices
      Precondition: graph should exist; src, dest must be valid vertex indices
      Input       : graph (GraphType), src (int), dest (int), weight (int)
      Output      : graph (GraphType)
      Postcondition: Edge is added in both directions in adjacency matrix

   4. GraphType removeEdge(GraphType graph, int src, int dest);
      Purpose     : Remove the edge between two vertices
      Precondition: graph should exist; edge must exist
      Input       : graph (GraphType), src (int), dest (int)
      Output      : graph (GraphType)
      Postcondition: Edge is removed from adjacency matrix

   5. void displayGraph(GraphType graph);
      Purpose     : Display the adjacency matrix of the graph
      Precondition: graph should exist
      Input       : graph (GraphType)
      Output      : None
      Postcondition: Adjacency matrix is printed to stdout

   6. MSTResult primMST(GraphType graph);
      Purpose     : Apply Prim's algorithm to find the Minimum Spanning Tree
      Precondition: graph should exist and be connected
      Input       : graph (GraphType)
      Output      : MSTResult
      Postcondition: MST is computed and stored in MSTResult

   7. void displayMST(GraphType graph, MSTResult result);
      Purpose     : Display the edges and total cost of the MST
      Precondition: primMST() must have been called
      Input       : graph (GraphType), result (MSTResult)
      Output      : None
      Postcondition: MST edges and total cost are printed to stdout
*/

// Code

#ifndef PRIMS_ADT_H
#define PRIMS_ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* ---- Constants ---- */
#define MAX_VERTICES 20
#define INF          INT_MAX

/* ---- Element type ---- */
typedef int weightType;

/* ---- Graph Structure ---- */
typedef struct {
    int        vertices;
    weightType adjMatrix[MAX_VERTICES][MAX_VERTICES];
    char       vertexLabel[MAX_VERTICES][4];
} GraphNode;

typedef GraphNode* GraphType;

/* ---- MST Result Structure ---- */
typedef struct {
    int parent[MAX_VERTICES];
    int key[MAX_VERTICES];
    int inMST[MAX_VERTICES];
    int totalCost;
} MSTResult;

/* ---- Function Prototypes ---- */

GraphType createGraph(int vertices);

GraphType destroyGraph(GraphType graph);

GraphType addEdge(GraphType graph, int src, int dest, int weight);

GraphType removeEdge(GraphType graph, int src, int dest);

void displayGraph(GraphType graph);

MSTResult primMST(GraphType graph);

void displayMST(GraphType graph, MSTResult result);

#endif /* PRIMS_ADT_H */
