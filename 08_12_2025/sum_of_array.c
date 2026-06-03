#include <stdio.h>
#include <malloc.h>
void main()
{
    int i, n, sum = 0;
    int *a;

    printf("Enter the size of array :\n");
    scanf("%d", &n);

    a = (int *)malloc(n * sizeof(int));
    printf("Enter Elements of the List \n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", a + i);
    }

    
    printf("Entered array is : ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    for (i = 0; i < n; i++)
    {
        sum = sum + *(a + i);
    }

    printf("\nSum of all elements in array = %d\n", sum);
}