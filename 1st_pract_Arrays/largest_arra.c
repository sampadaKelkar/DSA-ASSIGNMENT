#include <stdio.h>
void main()
{
    int i, sum_even = 0, sum_odd = 0;
    int a[10] = {2, 4, 8, 6, 10, 1, 3, 5, 7, 9};

    for (i = 0; i < 10; i++)
    {
        if (a[i] % 2 == 0)
        {
            sum_even = sum_even + a[i];
        }
        else
        {
            sum_odd = sum_odd + a[i];
        }
    }
   printf("Sum of even numbers: %d\n", sum_even);
   printf("Sum of odd numbers: %d\n", sum_odd);
}
