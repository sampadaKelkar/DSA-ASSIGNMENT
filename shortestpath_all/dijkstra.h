/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Dijkstra's Algorithm (Shortest Path) ----

   STRUCTURE :

   Graph is represented using an Adjacency Matrix.

   Each graph has :
     1. vertices  -> number of vertices
     2. matrix[][] -> weight of edges

   DGraphType is a pointer to DGraph structure.

   Additional Arrays used:
     1. dist[]    -> shortest distances
     2. visited[] -> visited vertices tracking

   ============================================================ */

#ifndef DIJKSTRA_ADT_H
#define DIJKSTRA_ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* ---- Constants ---- */
#define MAX_VERTICES 20
#define INF INT_MAX

/* ---- Graph Structure ---- */
typedef struct {
    int vertices;
    int matrix[MAX_VERTICES][MAX_VERTICES];
} DGraph;

typedef DGraph* DGraphType;

/* ---- Function Prototypes ---- */

/* Create graph 
   Purpose : Initializes a directed graph with a specified number of vertices.
   Precondition: graph shouldnt exist
   Input   : Number of vertices (int)
   Output  : dgraph (DGraphType)
   Postcondition: A graph with the specified number of vertices is created and returned.

*/
DGraphType createDGraph(int vertices);

/* Add directed edge 
    Purpose : Adds a directed edge from source to destination with a specified weight.
    Precondition: graph should exist, src and dest should be valid vertices
    Input   : graph (DGraphType), src (int), dest (int), weight (int)
    Output  : Updated graph (DGraphType)
    Postcondition: The directed edge is added to the graph's adjacency matrix with the specified weight.
*/
DGraphType addDEdge(DGraphType graph, int src, int dest, int weight);

/* Display graph 
    Purpose : Displays the adjacency matrix of the graph.
    Precondition: graph should exist
    Input   : graph (DGraphType)
    Output  : None
    Postcondition: The adjacency matrix of the graph is displayed.
*/
void displayDGraph(DGraphType graph);

/* Dijkstra Algorithm 
    Purpose : Computes the shortest path from a source vertex to all other vertices using Dijkstra's algorithm.
    Precondition: graph should exist, source should be a valid vertex
    Input   : graph (DGraphType), source (int)
    Output  : None (shortest paths are printed to console)
    Postcondition: The shortest path from the source vertex to all other vertices is computed and displayed.
*/
void dijkstra(DGraphType graph, int source);

/* Delete graph
    Purpose : Frees the memory allocated for the graph.
    Precondition: graph should exist
    Input   : graph (DGraphType)
    Output  : None
    Postcondition: The memory allocated for the graph is freed, and the graph pointer is set to NULL.
*/
void deleteDGraph(DGraphType graph);

#endif