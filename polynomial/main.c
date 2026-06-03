#include <stdio.h>
#include "poly.h"

int main() {

    polyType p1 = createPoly();
    polyType p2 = createPoly();
    polyType result = createPoly();

    int n, coeff, exp;

    /* Input first polynomial */
    printf("Enter number of terms in Polynomial 1: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter coefficient and exponent: ");
        scanf("%d %d", &coeff, &exp);
        p1 = insertTerm(p1, coeff, exp);
    }

    /* Input second polynomial */
    printf("Enter number of terms in Polynomial 2: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter coefficient and exponent: ");
        scanf("%d %d", &coeff, &exp);
        p2 = insertTerm(p2, coeff, exp);
    }

    /* Display polynomials */
    printf("\nPolynomial 1: ");
    displayPoly(p1);

    printf("Polynomial 2: ");
    displayPoly(p2);

    /* Add polynomials */
    result = addPoly(p1, p2);

    printf("Resultant Polynomial: ");
    displayPoly(result);

    /* Free memory */
    p1 = destroyPoly(p1);
    p2 = destroyPoly(p2);
    result = destroyPoly(result);

    return 0;
}
