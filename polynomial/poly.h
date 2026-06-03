#ifndef POLY_H
#define POLY_H

/*=========================================================
  FILE NAME : poly.h
  ADT NAME  : Polynomial ADT using Singly Linked List

  ADT SPECIFICATION
  -----------------
  1. Objects:
     A polynomial represented as a linked list of terms.
     Each term contains a coefficient and an exponent.

  2. Operations:
     createPoly, insertTerm, addPoly,
     displayPoly, destroyPoly
Operations
🔹 1. createPoly

Function:Initializes an empty polynomial.
Input:None
Preconditions:None
Output:Poly (pointer to polynomial)
Postconditions:Polynomial is created and is empty
Poly = NULL

🔹 2. insertTerm

Function:
Inserts a term into the polynomial in proper order of exponent.
If a term with the same exponent already exists, coefficients are added.

Input:
Poly, coef, exp

Preconditions:
Polynomial exists

Output:
Updated polynomial

Postconditions:

New term is inserted in descending order of exponent

If exponent already exists, coefficient is updated

Polynomial remains ordered

🔹 3. addPoly

Function:
Adds two polynomials and stores the result in a new polynomial.

Input:
Poly1, Poly2

Preconditions:
Both polynomials exist

Output:
ResultPoly

Postconditions:

ResultPoly contains sum of corresponding terms

Terms with same exponent are combined

ResultPoly is ordered by descending exponent

🔹 4. displayPoly

Function:
Displays the polynomial in standard mathematical form.

Input:
Poly

Preconditions:
Polynomial exists

Output:
Polynomial expression (e.g., 5x^3 + 2x^1 + 7)

Postconditions:
Polynomial is displayed without modification

🔹 5. destroyPoly

Function:
Deletes all terms of the polynomial and frees memory.

Input:
Poly

Preconditions:
Polynomial exists

Output:
Empty polynomial

Postconditions:

All nodes are deallocated

Poly = NULL
  3. Preconditions:
     Polynomial must be created before operations.

  4. Postconditions:
     Polynomial terms are stored in descending
     order of exponent.

  5. Invariants:
     No two terms have the same exponent.
=========================================================*/

/*----------- Structure Definition -----------*/
typedef struct polyNode
{
   int coeff;             // coefficient of term
   int exp;               // exponent of term
   struct polyNode *next; // pointer to next term
} polyNode;

typedef polyNode *polyType;

/*----------- ADT Operations -----------*/
polyType createPoly();
polyType insertTerm(polyType poly, int coeff, int exp);
polyType addPoly(polyType p1, polyType p2);
void displayPoly(polyType poly);
polyType destroyPoly(polyType poly);

#endif
