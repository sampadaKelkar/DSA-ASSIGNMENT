/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Floyd Warshall Algorithm (All Pair Shortest Path) ----

   STRUCTURE :

   Graph is represented using an Adjacency Matrix.

   Each graph has :
     1. vertices
     2. matrix[][]

   Algorithm computes shortest path between ALL pairs.

   ============================================================ */

#ifndef FLOYD_ADT_H
#define FLOYD_ADT_H

#include <stdio.h>
#include <stdlib.h>


/* ---- Constants ---- */
#define MAX_VERTICES 20
#define INF INT_MAX

/* ---- Graph Structure ---- */
typedef struct {
    int vertices;
    int matrix[MAX_VERTICES][MAX_VERTICES];
} FGraph;

typedef FGraph* FGraphType;

/* ---- Function Prototypes ---- */

/* Create graph 
    Purpose : Initializes a graph with a specified number of vertices.
    Precondition: graph shouldnt exist
    Input   : Number of vertices (int)
    Output  : graph (FGraphType)
    Postcondition: A graph with the specified number of vertices is created and returned.
*/
FGraphType createFGraph(int vertices);

/* Add edge 
    Purpose : Adds an edge from source to destination with a specified weight.
    Precondition: graph should exist, src and dest should be valid vertices
    Input   : graph (FGraphType), src (int), dest (int), weight (int)
    Output  : Updated graph (FGraphType)
    Postcondition: The edge is added to the graph's adjacency matrix with the specified weight.
*/
FGraphType addFEdge(FGraphType graph, int src, int dest, int weight);

/* Display graph
    Purpose : Displays the adjacency matrix of the graph.
    Precondition: graph should exist
    Input   : graph (FGraphType)
    Output  : None
    Postcondition: The adjacency matrix of the graph is displayed.
*/
void displayFGraph(FGraphType graph);

/* Floyd Warshall Algorithm 
    Purpose : Computes the shortest path between all pairs of vertices using Floyd Warshall algorithm.
    Precondition: graph should exist
    Input   : graph (FGraphType)
    Output  : None (shortest paths are printed to console)
    Postcondition: The shortest path between all pairs of vertices is computed and displayed.
*/
void floydWarshall(FGraphType graph);

/* Delete graph 
    Purpose : Frees the memory allocated for the graph.
    Precondition: graph should exist
    Input   : graph (FGraphType)
    Output  : None
    Postcondition: The memory allocated for the graph is freed, and the graph pointer is set to NULL.
*/
void deleteFGraph(FGraphType graph);

#endif