/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Graph using Adjacency Matrix ----

   STRUCTURE:

   Graph is represented using a 2D matrix.

   Each graph has:
     1. vertices -> number of vertices
     2. matrix[][] -> adjacency matrix storing edges

   GraphType is pointer to GraphNode.

   ----------------- OPERATIONS -----------------

   1. createGraph(vertices)
      Purpose     : Create empty graph
      Precondition: vertices > 0
      Input       : vertices
      Output      : graph
      Postcondition: matrix initialized to 0

   2. addEdge(graph, src, dest)
      Purpose     : Add edge
      Precondition: valid vertices
      Input       : src, dest
      Output      : graph
      Postcondition: matrix[src][dest] = 1

   3. displayGraph(graph)
      Purpose     : Display matrix
      Precondition: graph exists
      Input        : graph
      Output      : matrix printed
      Postcondition: graph unchanged

   4. destroyGraph(graph)
      Purpose     : free memory
      Precondition: graph exists
      Input       : graph
      Output      : NULL
      Postcondition: graph NULL

   ============================================================ */

#ifndef MATRIX_ADT_H
#define MATRIX_ADT_H

#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct MatrixGraphNode {
    int vertices;
    int matrix[MAX][MAX];
} MatrixGraphNode;

typedef MatrixGraphNode* MatrixGraphType;

MatrixGraphType createMatrixGraph(int vertices);
MatrixGraphType addMatrixEdge(MatrixGraphType g, int src, int dest);
void displayMatrixGraph(MatrixGraphType g);
MatrixGraphType destroyMatrixGraph(MatrixGraphType g);

#endif