#include <stdio.h>

int Max(int L[], int n)
{
    if (n == 1)
        return L[0];

    int m = Max(L, n - 1);

    if (L[n - 1] > m)
        return L[n - 1];
    else
        return m;
}

int main(void)
{
    int L[] = {3, 8, 2, 10, 5};
    int n = sizeof(L) / sizeof(L[0]);

    printf("表中的最大整数是：%d\n", Max(L, n));

    return 0;
}
