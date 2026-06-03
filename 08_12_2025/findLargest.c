#include <stdio.h>

int findLargest(int *a, int *b) {
    if(*a == *b){
        printf("Both numbers are equal: %d\n", *a);
        return *a;   
    }
    else if (*a > *b) {
       printf("The largest number is: %d\n", *a); 
       return *a;
    } else {
       printf("The largest number is: %d\n", *b);
         return *b;
    }
}

int main() {
    int a, b;
    
    printf("Largest Number Finder\n");
    printf("Enter the first number: ");
    scanf("%d", &a);
    
    printf("Enter the second number: ");
    scanf("%d", &b);
    findLargest(&a, &b);
    return 0;
}
