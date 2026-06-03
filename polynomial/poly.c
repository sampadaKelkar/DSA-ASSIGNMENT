#include <stdio.h>
#include <stdlib.h>
#include "poly.h"

/*------------------------------------------------
  Function: createPoly
  Purpose : Create an empty polynomial
  Return  : NULL (empty polynomial)
------------------------------------------------*/
polyType createPoly() {
    return NULL;
}

/*------------------------------------------------
  Function: insertTerm
  Purpose : Insert a term in sorted order (by exp)
  Input   : poly, coefficient, exponent
  Return  : Updated polynomial
------------------------------------------------*/
polyType insertTerm(polyType poly, int coeff, int exp) {

    if (coeff == 0)
        return poly;   // zero term ignored

    polyNode *newNode = (polyNode *)malloc(sizeof(polyNode));
    newNode->coeff = coeff;
    newNode->exp = exp;
    newNode->next = NULL;

    /* Case 1: Empty polynomial OR highest exponent */
    if (poly == NULL || poly->exp < exp) {
        newNode->next = poly;
        return newNode;
    }

    polyNode *curr = poly;

    /* Traverse to find correct position */
    while (curr->next != NULL && curr->next->exp > exp)
        curr = curr->next;

    /* Case 2: Same exponent → add coefficients */
    if (curr->next != NULL && curr->next->exp == exp) {
        curr->next->coeff += coeff;
        free(newNode);
        return poly;
    }

    /* Case 3: Insert in between */
    newNode->next = curr->next;
    curr->next = newNode;

    return poly;
}

/*------------------------------------------------
  Function: addPoly
  Purpose : Add two polynomials
  Input   : p1, p2
  Return  : Resultant polynomial
------------------------------------------------*/
polyType addPoly(polyType p1, polyType p2) {

    polyType result = createPoly();

    while (p1 != NULL && p2 != NULL) {

        if (p1->exp > p2->exp) {
            result = insertTerm(result, p1->coeff, p1->exp);
            p1 = p1->next;
        }
        else if (p2->exp > p1->exp) {
            result = insertTerm(result, p2->coeff, p2->exp);
            p2 = p2->next;
        }
        else {
            result = insertTerm(result,
                                p1->coeff + p2->coeff,
                                p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }

    /* Copy remaining terms */
    while (p1 != NULL) {
        result = insertTerm(result, p1->coeff, p1->exp);
        p1 = p1->next;
    }

    while (p2 != NULL) {
        result = insertTerm(result, p2->coeff, p2->exp);
        p2 = p2->next;
    }

    return result;
}

/*------------------------------------------------
  Function: displayPoly
  Purpose : Display polynomial in standard form
------------------------------------------------*/
void displayPoly(polyType poly) {

    if (poly == NULL) {
        printf("0\n");
        return;
    }

    while (poly != NULL) {
        printf("%dx^%d", poly->coeff, poly->exp);
        if (poly->next != NULL)
            printf(" + ");
        poly = poly->next;
    }
    printf("\n");
}

/*------------------------------------------------
  Function: destroyPoly
  Purpose : Free all allocated memory
------------------------------------------------*/
polyType destroyPoly(polyType poly) {

    polyNode *temp;

    while (poly != NULL) {
        temp = poly;
        poly = poly->next;
        free(temp);
    }
    return NULL;
}
